#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "GameCardWidget.h"
#include "GameEditorDialog.h"
#include "database/DatabaseManager.h"

#include <QHeaderView>
#include <QMessageBox>
#include <QPixmap>
#include <QStatusBar>

namespace {

void clearLayout(QLayout *layout)
{
    if (!layout) return;
    QLayoutItem *item = nullptr;
    while ((item = layout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->setParent(nullptr);
            delete item->widget();
        }
        delete item;
    }
}

void setScaledLabelImage(QLabel *label, const QString &path)
{
    if (!label) return;
    QPixmap pix(path);
    if (pix.isNull()) {
        label->clear();
        label->setText("No Image");
        label->setStyleSheet("background-color: #171a21; color: #67707b; border-radius: 6px;");
        return;
    }
    const QSize target = label->size().isEmpty() ? QSize(400, 225) : label->size();
    label->setPixmap(pix.scaled(target, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    label->setStyleSheet("background-color: #171a21; border-radius: 6px;");
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Connect database on startup
    QString dbErr;
    if (!DatabaseManager::instance().connect(&dbErr)) {
        statusBar()->showMessage("Database disconnected: " + dbErr);
        QMessageBox::critical(this, "Database Connection Error",
                              "Could not connect to MySQL.\n\n" + dbErr +
                              "\n\nConfigure credentials via config.ini or GAMEVAULT_DB_PASS.");
    } else {
        statusBar()->showMessage("Connected to PureGameStorefrontDB");
    }

    // Configure Billing inputs
    ui->comboBox_funds->addItems({"$10.00", "$25.00", "$50.00", "$100.00"});
    ui->line_expiry->setInputMask("99/99;_");

    // Configure Admin table
    ui->table_admin_games->setColumnCount(6);
    ui->table_admin_games->setHorizontalHeaderLabels(
        {"ID", "Title", "Developer", "Genre", "Price", "Release Date"});
    ui->table_admin_games->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->table_admin_games->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui->table_admin_games->setAlternatingRowColors(true);
    ui->table_admin_games->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->table_admin_games->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->table_admin_games->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Configure Cart table
    ui->table_cart->setColumnCount(3);
    ui->table_cart->setHorizontalHeaderLabels({"Game Title", "Genre", "Price"});
    ui->table_cart->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->table_cart->verticalHeader()->setVisible(false);
    ui->table_cart->setAlternatingRowColors(true);
    ui->table_cart->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->table_cart->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->table_cart->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Live Storefront search & genre filtering
    connect(ui->lineEdit_search, &QLineEdit::textChanged, this, &MainWindow::refreshStoreGrid);
    connect(ui->combo_genre, &QComboBox::currentTextChanged, this, &MainWindow::refreshStoreGrid);

    // Press Enter on login password field to submit login
    connect(ui->line_password, &QLineEdit::returnPressed, this, &MainWindow::on_btn_login_clicked);

    // Logout buttons across pages
    connect(ui->btn_logout_p2, &QPushButton::clicked, this, &MainWindow::logout);
    connect(ui->btn_logout_admin, &QPushButton::clicked, this, &MainWindow::logout);
    connect(ui->btn_logout_p6, &QPushButton::clicked, this, &MainWindow::logout);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::switchToPage(int index)
{
    ui->stackedWidget->setCurrentIndex(index);
}

// ── Authentication ────────────────────────────────────────────────────────────

void MainWindow::on_btn_login_clicked()
{
    QString err;
    User loggedIn;
    if (!m_authService.login(ui->line_username->text(), ui->line_password->text(), loggedIn, err)) {
        QMessageBox::warning(this, "Login Failed", err);
        return;
    }

    m_currentUser = loggedIn;
    ui->line_password->clear();
    updateWalletDisplay();
    updateCartBadge();

    if (m_currentUser.isAdmin()) {
        loadAdminTable();
        switchToPage(2);
        statusBar()->showMessage("Signed in as Admin: " + m_currentUser.username);
    } else {
        // Populate genres once on login without triggering redundant queries
        ui->combo_genre->blockSignals(true);
        ui->combo_genre->clear();
        ui->combo_genre->addItems(m_storeService.fetchGenres());
        ui->combo_genre->blockSignals(false);

        refreshStoreGrid();
        switchToPage(1);
        statusBar()->showMessage("Signed in as " + m_currentUser.username);
    }
}

void MainWindow::on_btn_signup_clicked()
{
    QString err;
    if (m_authService.signup(ui->line_username->text(), ui->line_password->text(), err)) {
        QMessageBox::information(this, "Account Created",
                                 "Account created successfully! You can now sign in.");
        ui->line_password->clear();
    } else {
        QMessageBox::warning(this, "Sign Up Error", err);
    }
}

void MainWindow::logout()
{
    m_currentUser = User{};
    m_currentGameId = -1;
    ui->line_username->clear();
    ui->line_password->clear();
    ui->lineEdit_search->clear();
    switchToPage(0);
    statusBar()->showMessage("Signed out");
}

// ── Wallet & Cart Helpers ─────────────────────────────────────────────────────

void MainWindow::updateWalletDisplay()
{
    if (!m_currentUser.isValid()) return;
    m_currentUser.walletBalance = m_authService.getWalletBalance(m_currentUser.id);
    const QString text = QString("Balance: $%1").arg(m_currentUser.walletBalance, 0, 'f', 2);
    ui->lbl_wallet_p2->setText(text);
    ui->lbl_wallet_p4->setText(text);
    ui->lbl_wallet_p6->setText(text);
}

void MainWindow::updateCartBadge()
{
    if (!m_currentUser.isValid()) return;
    const int count = m_storeService.getCartCount(m_currentUser.id);
    const QString label = count > 0
                              ? QString("Cart (%1) && Library").arg(count)
                              : QString("Cart && Library");
    ui->btn_go_to_hub->setText(label);
    ui->btn_hub_p4->setText(label);
}

// ── Storefront (Page 1) ───────────────────────────────────────────────────────

void MainWindow::refreshStoreGrid()
{
    auto *grid = qobject_cast<QGridLayout*>(ui->container_store->layout());
    clearLayout(grid);

    const QList<Game> games = m_storeService.fetchGames(
        m_currentUser.id, ui->lineEdit_search->text(), ui->combo_genre->currentText());

    if (games.isEmpty()) {
        auto *emptyLbl = new QLabel("No games matched your search criteria.");
        emptyLbl->setAlignment(Qt::AlignCenter);
        emptyLbl->setStyleSheet("color: #8f98a0; font-size: 15px; padding: 40px;");
        grid->addWidget(emptyLbl, 0, 0);
        return;
    }

    int row = 0, col = 0;
    const int columns = 4;
    for (const Game &g : games) {
        auto *card = new GameCardWidget(g, ui->container_store);
        connect(card, &GameCardWidget::viewDetailsRequested, this, &MainWindow::openGameDetails);
        grid->addWidget(card, row, col);
        if (++col >= columns) {
            col = 0;
            ++row;
        }
    }
    // Keep cards top-left aligned when few results appear
    grid->setRowStretch(row + 1, 1);
    grid->setColumnStretch(columns, 1);
}

void MainWindow::on_btn_add_funds_p2_clicked()
{
    m_billingReturnPage = 1;
    switchToPage(4);
}

void MainWindow::on_btn_go_to_hub_clicked()
{
    loadUserHub();
    switchToPage(5);
}

// ── Admin Panel (Page 2) ──────────────────────────────────────────────────────

void MainWindow::loadAdminTable()
{
    const QList<Game> games = m_adminService.fetchAllGames();
    ui->table_admin_games->setRowCount(0);

    int row = 0;
    for (const Game &g : games) {
        ui->table_admin_games->insertRow(row);
        ui->table_admin_games->setItem(row, 0, new QTableWidgetItem(QString::number(g.id)));
        ui->table_admin_games->setItem(row, 1, new QTableWidgetItem(g.title));
        ui->table_admin_games->setItem(row, 2, new QTableWidgetItem(g.developer));
        ui->table_admin_games->setItem(row, 3, new QTableWidgetItem(g.genre));
        ui->table_admin_games->setItem(row, 4, new QTableWidgetItem(QString("$%1").arg(g.basePrice, 0, 'f', 2)));
        ui->table_admin_games->setItem(row, 5, new QTableWidgetItem(g.releaseDate));
        ++row;
    }
}

void MainWindow::on_btn_admin_add_clicked()
{
    GameEditorDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    QString err;
    if (m_adminService.addGame(dlg.gameData(), err)) {
        QMessageBox::information(this, "Game Added", "The game has been added to the catalog.");
        loadAdminTable();
    } else {
        QMessageBox::critical(this, "Error", err);
    }
}

void MainWindow::on_btn_admin_edit_clicked()
{
    const int row = ui->table_admin_games->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection Required", "Select a game from the table to edit.");
        return;
    }

    const int gameId = ui->table_admin_games->item(row, 0)->text().toInt();
    Game existing;
    if (!m_storeService.fetchGameDetails(gameId, -1, existing)) {
        QMessageBox::warning(this, "Error", "Could not load selected game details.");
        return;
    }

    GameEditorDialog dlg(this, &existing);
    if (dlg.exec() != QDialog::Accepted) return;

    QString err;
    if (m_adminService.updateGame(dlg.gameData(), err)) {
        QMessageBox::information(this, "Updated", "Game details updated successfully.");
        loadAdminTable();
    } else {
        QMessageBox::critical(this, "Error", err);
    }
}

void MainWindow::on_btn_delete_game_clicked()
{
    const int row = ui->table_admin_games->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Selection Required", "Please select a game to delete.");
        return;
    }

    const int id = ui->table_admin_games->item(row, 0)->text().toInt();
    const QString title = ui->table_admin_games->item(row, 1)->text();

    const auto reply = QMessageBox::question(
        this, "Confirm Deletion",
        QString("Permanently remove \"%1\" from the store?").arg(title),
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes) return;

    QString err;
    if (m_adminService.deleteGame(id, err)) {
        QMessageBox::information(this, "Deleted", QString("\"%1\" removed.").arg(title));
        loadAdminTable();
    } else {
        QMessageBox::critical(this, "Cannot Delete", err);
    }
}

void MainWindow::on_btn_admin_refresh_clicked()
{
    loadAdminTable();
}

// ── Game Details (Page 3) ─────────────────────────────────────────────────────

void MainWindow::openGameDetails(int gameId)
{
    Game game;
    if (!m_storeService.fetchGameDetails(gameId, m_currentUser.id, game)) {
        QMessageBox::warning(this, "Error", "Failed to load game details.");
        return;
    }

    m_currentGameId = game.id;

    ui->textBrowser->setHtml(QString(
        "<h2 style='color:#ffffff; margin:0 0 8px 0;'>%1</h2>"
        "<p style='color:#c6d4df; line-height:1.6; margin:0;'>"
        "<b>Genre:</b> <span style='color:#66c0f4;'>%2</span><br>"
        "<b>Developer:</b> %3 &nbsp;|&nbsp; <b>Publisher:</b> %4<br>"
        "<b>Release Date:</b> %5</p>")
        .arg(game.title.toHtmlEscaped(),
             game.genre.toHtmlEscaped(),
             game.developer.toHtmlEscaped(),
             game.publisher.toHtmlEscaped(),
             game.releaseDate.isEmpty() ? "N/A" : game.releaseDate.toHtmlEscaped()));

    ui->lbl_detail_price->setText(
        game.isOwned ? "✓ OWNED IN LIBRARY" : QString("$%1").arg(game.basePrice, 0, 'f', 2));

    ui->btn_purchase->setEnabled(!game.isOwned);
    ui->btn_add_to_cart->setEnabled(!game.isOwned);
    ui->btn_purchase->setText(game.isOwned ? "Already Owned" : "Purchase Now");

    QString formattedDesc = game.description.toHtmlEscaped();
    formattedDesc.replace("\n", "<br>");
    ui->Game_Description->setHtml(QString(
        "<h3 style='color:#66c0f4; margin-top:0;'>About This Game</h3>"
        "<p style='color:#c6d4df; font-size:14px; line-height:1.65;'>%1</p>")
        .arg(formattedDesc));

    auto formatReqs = [](const QString &heading, QString data) {
        if (data.trimmed().isEmpty()) data = "Not specified.";
        return QString("<h3 style='color:#66c0f4; margin-top:0;'>%1</h3>"
                       "<p style='color:#c6d4df; font-size:13px; line-height:1.7;'>%2</p>")
            .arg(heading, data.replace("\n", "<br>"));
    };

    ui->System_Req_min->setHtml(formatReqs("Minimum System Requirements", game.minRequirements));
    ui->System_Req_rec->setHtml(formatReqs("Recommended System Requirements", game.recRequirements));

    setScaledLabelImage(ui->lbl_detail_image, game.coverImagePath);
    setScaledLabelImage(ui->label_7, game.screenshot1Path);
    setScaledLabelImage(ui->label_8, game.screenshot2Path);
    setScaledLabelImage(ui->label_4, game.screenshot3Path);
    setScaledLabelImage(ui->label_5, game.screenshot4Path);

    // Load community reviews
    const QList<Review> reviews = m_storeService.fetchReviews(game.id);
    QString revHtml = "<h3 style='color:#66c0f4; margin-top:0;'>Community Reviews</h3>";
    if (reviews.isEmpty()) {
        revHtml += "<p style='color:#8f98a0;'>No user reviews yet.</p>";
    } else {
        for (const Review &r : reviews) {
            const QString badge = r.isRecommended
                                      ? "<span style='color:#a4d007; font-weight:bold;'>👍 Recommended</span>"
                                      : "<span style='color:#e74c3c; font-weight:bold;'>👎 Not Recommended</span>";
            revHtml += QString("<div style='margin-bottom:10px; padding-bottom:8px; border-bottom:1px solid #355570;'>"
                               "%1 &nbsp;—&nbsp; <b>%2</b> <span style='color:#8f98a0;'>(%3)</span><br>"
                               "<span style='color:#c6d4df;'>%4</span></div>")
                           .arg(badge, r.username.toHtmlEscaped(), r.reviewDate, r.reviewText.toHtmlEscaped());
        }
    }
    ui->text_reviews->setHtml(revHtml);

    updateWalletDisplay();
    updateCartBadge();
    switchToPage(3);
}

void MainWindow::on_btn_back_to_page_clicked()
{
    refreshStoreGrid();
    switchToPage(1);
}

void MainWindow::on_btn_purchase_clicked()
{
    QString msg;
    if (m_storeService.purchaseSingleGame(m_currentUser.id, m_currentGameId, msg)) {
        updateWalletDisplay();
        updateCartBadge();
        QMessageBox::information(this, "Purchase Complete", msg);
        openGameDetails(m_currentGameId);
    } else {
        QMessageBox::warning(this, "Purchase Failed", msg);
    }
}

void MainWindow::on_btn_add_to_cart_clicked()
{
    QString msg;
    if (m_storeService.addToCart(m_currentUser.id, m_currentGameId, msg)) {
        updateCartBadge();
        QMessageBox::information(this, "Cart Updated", msg);
    } else {
        QMessageBox::information(this, "Cart", msg);
    }
}

void MainWindow::on_btn_add_funds_p4_clicked()
{
    m_billingReturnPage = 3;
    switchToPage(4);
}

void MainWindow::on_btn_hub_p4_clicked()
{
    loadUserHub();
    switchToPage(5);
}

// ── Billing / Add Funds (Page 4) ──────────────────────────────────────────────

void MainWindow::on_btn_confirm_payment_clicked()
{
    QString amtStr = ui->comboBox_funds->currentText();
    amtStr.remove('$');
    const double amount = amtStr.toDouble();

    QString msg;
    if (m_billingService.addFunds(m_currentUser.id, amount,
                                  ui->line_card_name->text(),
                                  ui->line_card_number->text(),
                                  ui->line_expiry->text(),
                                  ui->line_cvv->text(),
                                  msg)) {
        updateWalletDisplay();
        ui->line_card_number->clear();
        ui->line_cvv->clear();
        QMessageBox::information(this, "Payment Approved", msg);
        switchToPage(m_billingReturnPage);
    } else {
        QMessageBox::warning(this, "Payment Validation Error", msg);
    }
}

void MainWindow::on_btn_back_from_billing_clicked()
{
    switchToPage(m_billingReturnPage);
}

// ── User Hub: Cart + Library (Page 5) ─────────────────────────────────────────

void MainWindow::loadUserHub()
{
    updateWalletDisplay();
    updateCartBadge();

    double total = 0.0;
    const QList<CartItem> items = m_storeService.fetchCart(m_currentUser.id, total);

    ui->table_cart->setRowCount(0);
    int row = 0;
    for (const CartItem &item : items) {
        ui->table_cart->insertRow(row);
        auto *titleItem = new QTableWidgetItem(item.title);
        titleItem->setData(Qt::UserRole, item.gameId);
        ui->table_cart->setItem(row, 0, titleItem);
        ui->table_cart->setItem(row, 1, new QTableWidgetItem(item.genre));
        ui->table_cart->setItem(row, 2, new QTableWidgetItem(QString("$%1").arg(item.price, 0, 'f', 2)));
        ++row;
    }

    ui->lbl_total_cart->setText(QString("Total: $%1").arg(total, 0, 'f', 2));
    loadLibraryGrid();
}

void MainWindow::loadLibraryGrid()
{
    auto *grid = qobject_cast<QGridLayout*>(ui->scrollAreaWidgetContents->layout());
    clearLayout(grid);

    const QList<LibraryItem> owned = m_storeService.fetchLibrary(m_currentUser.id);
    if (owned.isEmpty()) {
        auto *emptyLbl = new QLabel("Your library is empty.\nBrowse the storefront to add games!");
        emptyLbl->setAlignment(Qt::AlignCenter);
        emptyLbl->setStyleSheet("color: #8f98a0; font-size: 14px; padding: 40px;");
        grid->addWidget(emptyLbl, 0, 0);
        return;
    }

    int row = 0, col = 0;
    const int columns = 3;
    for (const LibraryItem &item : owned) {
        auto *card = new GameCardWidget(item, ui->scrollAreaWidgetContents);
        connect(card, &GameCardWidget::launchGameRequested, this,
                [this](int, const QString &title) {
                    QMessageBox::information(this, "Launching Game",
                                             QString("Launching \"%1\"...\n\nHave fun playing!").arg(title));
                });
        grid->addWidget(card, row, col);
        if (++col >= columns) {
            col = 0;
            ++row;
        }
    }
    grid->setRowStretch(row + 1, 1);
    grid->setColumnStretch(columns, 1);
}

void MainWindow::on_btn_checkout_clicked()
{
    QString msg;
    if (m_storeService.checkoutCart(m_currentUser.id, msg)) {
        QMessageBox::information(this, "Checkout Complete", msg);
        loadUserHub();
    } else {
        QMessageBox::warning(this, "Checkout", msg);
        loadUserHub();
    }
}

void MainWindow::on_btn_remove_selected_clicked()
{
    const int row = ui->table_cart->currentRow();
    if (row < 0 || !ui->table_cart->item(row, 0)) {
        QMessageBox::warning(this, "Selection Error", "Select a game from your cart to remove.");
        return;
    }

    const int gameId = ui->table_cart->item(row, 0)->data(Qt::UserRole).toInt();
    if (m_storeService.removeFromCart(m_currentUser.id, gameId))
        loadUserHub();
    else
        QMessageBox::critical(this, "Error", "Could not remove selected item.");
}

void MainWindow::on_btn_clear_all_clicked()
{
    if (ui->table_cart->rowCount() == 0) {
        QMessageBox::information(this, "Cart", "Your cart is already empty.");
        return;
    }

    const auto reply = QMessageBox::question(
        this, "Clear Cart", "Remove all games from your cart?",
        QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes && m_storeService.clearCart(m_currentUser.id))
        loadUserHub();
}

void MainWindow::on_btn_to_store_clicked()
{
    refreshStoreGrid();
    switchToPage(1);
}
