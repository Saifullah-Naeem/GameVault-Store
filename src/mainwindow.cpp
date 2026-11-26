#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QSqlTableModel>
#include <QDate>
#include <QRegularExpression>
#include <QInputDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    table_admin_games = new QTableWidget(ui->page_3);
    setupAdminPageDynamic();
    ui->comboBox_funds->addItems({"$10.00", "$25.00", "$50.00", "$100.00"});
    ui->line_expiry->setInputMask("99/99;_"); // Forces user to type exactly two digits, a slash, and two digits

    // DATABASE CONNECTION
    // ⚠ IMPORTANT: Change the password below to match your MySQL root password.
    // See README.md → Configuration for details.
    connectDatabase();

    // SEARCH BAR CONNECTION
    connect(ui->lineEdit_search, &QLineEdit::textChanged, this, [this](const QString &text){
        this->loadUserGrid(text);
    });

    // BUTTON CONNECTIONS
    connect(ui->btn_add_funds_p2, &QPushButton::clicked, this, &MainWindow::on_btn_add_funds_p2_clicked);
    connect(ui->btn_add_funds_p4, &QPushButton::clicked, this, &MainWindow::on_btn_add_funds_p4_clicked);
}

MainWindow::~MainWindow()
{
    if (db.isOpen()) {
        db.close();
    }
    delete ui;
}

void MainWindow::connectDatabase()
{
    db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");
    db.setUserName("root");
    // ⚠ TODO: Replace with your MySQL root password (or use an environment variable)
    db.setPassword("7243");
    db.setDatabaseName("PureGameStorefrontDB");

    if (!db.open()) {
        qDebug() << "Database Error:" << db.lastError().text();
    } else {
        qDebug() << "Database Connected Successfully";
    }
}

void MainWindow::navigateTo(int pageIndex)
{
    ui->stackedWidget->setCurrentIndex(pageIndex);
}

void MainWindow::loadAdminTable() {
    table_admin_games->setRowCount(0);
    QSqlQuery query("SELECT GameID, Title, Genre, BasePrice FROM Games");
    int row = 0;
    while (query.next()) {
        table_admin_games->insertRow(row);
        table_admin_games->setItem(row, 0, new QTableWidgetItem(query.value(0).toString()));
        table_admin_games->setItem(row, 1, new QTableWidgetItem(query.value(1).toString()));
        table_admin_games->setItem(row, 2, new QTableWidgetItem(query.value(2).toString()));
        table_admin_games->setItem(row, 3, new QTableWidgetItem("$" + query.value(3).toString()));
        row++;
    }
}

void MainWindow::on_btn_login_clicked()
{
    QString user = ui->line_username->text();
    QString pass = ui->line_password->text();

    QSqlQuery query;
    query.prepare("SELECT UserID, Role FROM Users WHERE Username = :u AND PasswordHash = :p");
    query.bindValue(":u", user);
    query.bindValue(":p", pass);

    if (query.exec() && query.next()) {
        currentLoggedInUserId = query.value(0).toInt();
        updateWalletDisplay();
        QString role = query.value(1).toString();

        if (role == "Admin") {
            navigateTo(2); // Admin Panel
            loadAdminTable();
        } else {
            navigateTo(1); // Storefront
            loadUserGrid();
        }
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid details!");
    }
}

void MainWindow::on_btn_buy_clicked()
{
    if (currentGameId == -1 || currentLoggedInUserId == -1) {
        QMessageBox::warning(this, "Error", "Please select a game and ensure you are logged in.");
        return;
    }

    QSqlQuery query;
    double gamePrice = 0;
    double userBalance = 0;

    query.prepare("SELECT BasePrice FROM Games WHERE GameID = :gid");
    query.bindValue(":gid", currentGameId);
    if (query.exec() && query.next()) gamePrice = query.value(0).toDouble();

    query.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
    query.bindValue(":uid", currentLoggedInUserId);
    if (query.exec() && query.next()) userBalance = query.value(0).toDouble();

    if (userBalance < gamePrice) {
        QMessageBox::critical(this, "Insufficient Funds", "You do not have enough balance to buy this game.");
        return;
    }

    db.transaction();

    QSqlQuery updateBalance;
    updateBalance.prepare("UPDATE Users SET WalletBalance = WalletBalance - :price WHERE UserID = :uid");
    updateBalance.bindValue(":price", gamePrice);
    updateBalance.bindValue(":uid", currentLoggedInUserId);

    QSqlQuery recordPurchase;
    recordPurchase.prepare("INSERT INTO UserGames (UserID, GameID, PurchaseDate) VALUES (:uid, :gid, CURDATE())");
    recordPurchase.bindValue(":uid", currentLoggedInUserId);
    recordPurchase.bindValue(":gid", currentGameId);

    if (updateBalance.exec() && recordPurchase.exec()) {
        db.commit();
        QSqlQuery check;
        check.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
        check.bindValue(":uid", currentLoggedInUserId);
        if (check.exec() && check.next()) {
            double newAmt = check.value(0).toDouble();
            QString text = QString("Balance: $%1").arg(newAmt, 0, 'f', 2);
            ui->lbl_wallet_p2->setText(text);
            ui->lbl_wallet_p4->setText(text);
        }
        QMessageBox::information(this, "Success", "Purchase successful! Your balance has been updated.");
        updateWalletDisplay();
    } else {
        db.rollback();
        qDebug() << "Purchase Failed:" << db.lastError().text();
        QMessageBox::warning(this, "Error", "Transaction failed. No money was taken.");
    }
}

void MainWindow::on_btn_signup_clicked()
{
    QString user = ui->line_username->text().trimmed();
    QString pass = ui->line_password->text().trimmed();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter both a username and password.");
        return;
    }

    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT Username FROM Users WHERE Username = :u");
    checkQuery.bindValue(":u", user);

    if (checkQuery.exec() && checkQuery.next()) {
        QMessageBox::warning(this, "Account Exists", "This username is already taken. Try logging in!");
        return;
    }

    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO Users (Username, PasswordHash, Role, WalletBalance) "
                        "VALUES (:u, :p, 'User', 0.00)");
    insertQuery.bindValue(":u", user);
    insertQuery.bindValue(":p", pass);

    if (insertQuery.exec()) {
        QMessageBox::information(this, "Success", "Account created successfully! You can now log in.");
        ui->line_password->clear();
    } else {
        qDebug() << "Signup Error:" << insertQuery.lastError().text();
        QMessageBox::critical(this, "Database Error", "Could not create account.");
    }
}

void MainWindow::loadGameDetails(int gameId)
{
    currentGameId = gameId;

    QSqlQuery query;
    query.prepare("SELECT Title, BasePrice, Description, CoverImagePath, Developer, Publisher, "
                  "Genre, Screenshot1Path, Screenshot2Path, Screenshot3Path, Screenshot4Path, "
                  "MinRequirements, RecRequirements FROM Games WHERE GameID = :id");
    query.bindValue(":id", gameId);

    if (query.exec() && query.next()) {
        QString title    = query.value(0).toString();
        double price     = query.value(1).toDouble();
        QString desc     = query.value(2).toString();
        QString coverPath = query.value(3).toString();
        QString dev      = query.value(4).toString();
        QString pub      = query.value(5).toString();
        QString genre    = query.value(6).toString();
        QString s1Path   = query.value(7).toString();
        QString s2Path   = query.value(8).toString();
        QString s3Path   = query.value(9).toString();
        QString s4Path   = query.value(10).toString();
        QString minReqs  = query.value(11).toString();
        QString recReqs  = query.value(12).toString();

        ui->textBrowser->setHtml(QString(
            "<h2 style='font-family: Arial; text-transform: uppercase; color: #c6d4df;'>%1</h2>"
            "<p style='font-family: Arial; font-size: 15px; color: #c6d4df;'>"
            "<b>Genres:</b> <span style='color: #66c0f4;'>%2</span><br>"
            "<b>Companies:</b> %3, %4</p>").arg(title, genre, dev, pub));

        ui->label_6->setText(QString("Price: $%1").arg(price));

        ui->Game_Description->setHtml(QString(
            "<div style='background-color: #2a475e; padding: 15px; font-family: Arial; color: #c6d4df;'>"
            "<h3 style='text-decoration: underline; margin-bottom: 10px; color: #66c0f4;'>Game Description:</h3>"
            "<p style='font-size: 14px; line-height: 1.6;'>%1</p>"
            "</div>").arg(desc));

        auto formatReqs = [](QString header, QString data) {
            return QString(
                "<div style='background-color: #2a475e; padding: 15px; font-family: Arial; color: #c6d4df;'>"
                "<h3 style='text-decoration: underline; text-transform: uppercase; font-size: 15px; color: #66c0f4;'>%1</h3>"
                "<ul style='font-size: 13px; line-height: 1.8;'>"
                "<li>%2</li>"
                "</ul></div>").arg(header, data.replace("\n", "</li><li>"));
        };

        ui->System_Req_min->setHtml(formatReqs("Minimum Configuration:", minReqs));
        ui->System_Req_rec->setHtml(formatReqs("Recommended Configuration:", recReqs));

        auto setScaledPixmap = [](QLabel* label, QString path) {
            if (!path.isEmpty()) {
                QPixmap pix(path);
                if (!pix.isNull()) {
                    label->setPixmap(pix.scaled(label->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                }
            } else {
                label->clear();
            }
        };

        setScaledPixmap(ui->lbl_detail_image, coverPath);
        setScaledPixmap(ui->label_7, s1Path);
        setScaledPixmap(ui->label_8, s2Path);
        setScaledPixmap(ui->label_4, s3Path);
        setScaledPixmap(ui->label_5, s4Path);

        navigateTo(3);
    } else {
        qDebug() << "Failed to fetch game details:" << query.lastError().text();
    }
}

void MainWindow::on_btn_back_to_page_clicked()
{
    navigateTo(1);
}

void MainWindow::on_pushButton_clicked()
{
    if (currentGameId == -1) {
        QMessageBox::warning(this, "Error", "No game selected!");
        return;
    }

    int currentUserId = currentLoggedInUserId;

    QSqlQuery priceQuery;
    priceQuery.prepare("SELECT Title, BasePrice FROM Games WHERE GameID = :gid");
    priceQuery.bindValue(":gid", currentGameId);
    double gamePrice = 0.0;
    QString gameTitle = "";

    if (priceQuery.exec() && priceQuery.next()) {
        gameTitle = priceQuery.value(0).toString();
        gamePrice = priceQuery.value(1).toDouble();
    } else {
        QMessageBox::critical(this, "Error", "Could not fetch game price.");
        return;
    }

    QSqlQuery walletQuery;
    walletQuery.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
    walletQuery.bindValue(":uid", currentUserId);
    double userBalance = 0.0;
    if (walletQuery.exec() && walletQuery.next()) {
        userBalance = walletQuery.value(0).toDouble();
    }

    if (userBalance < gamePrice) {
        QMessageBox::warning(this, "Insufficient Funds",
            QString("You need $%1 but only have $%2 in your wallet.").arg(gamePrice).arg(userBalance));
        return;
    }

    db.transaction();
    bool success = true;

    QSqlQuery updateWallet;
    updateWallet.prepare("UPDATE Users SET WalletBalance = WalletBalance - :price WHERE UserID = :uid");
    updateWallet.bindValue(":price", gamePrice);
    updateWallet.bindValue(":uid", currentUserId);
    if (!updateWallet.exec()) success = false;

    QSqlQuery recordTrans;
    recordTrans.prepare("INSERT INTO Transactions (UserID, TotalAmount, PaymentMethod) VALUES (:uid, :amount, 'Wallet')");
    recordTrans.bindValue(":uid", currentUserId);
    recordTrans.bindValue(":amount", gamePrice);
    if (!recordTrans.exec()) success = false;

    QSqlQuery grantLicense;
    grantLicense.prepare("INSERT INTO User_Licenses (UserID, GameID, PurchaseDate) VALUES (:uid, :gid, CURDATE())");
    grantLicense.bindValue(":uid", currentUserId);
    grantLicense.bindValue(":gid", currentGameId);
    if (!grantLicense.exec()) success = false;

    if (success) {
        db.commit();
        updateWalletDisplay();
        QMessageBox::information(this, "Purchase Successful",
            QString("You successfully bought %1 for $%2!").arg(gameTitle).arg(gamePrice));
    } else {
        db.rollback();
        QMessageBox::critical(this, "Error", "Transaction failed. No money was deducted.");
    }
}

void MainWindow::on_pushButton_2_clicked()
{
    if (currentGameId == -1 || currentLoggedInUserId == -1) {
        QMessageBox::warning(this, "Error", "Session error. Please log in again.");
        return;
    }

    QSqlQuery checkOwn;
    checkOwn.prepare("SELECT * FROM User_Licenses WHERE UserID = :uid AND GameID = :gid");
    checkOwn.bindValue(":uid", currentLoggedInUserId);
    checkOwn.bindValue(":gid", currentGameId);
    if (checkOwn.exec() && checkOwn.next()) {
        QMessageBox::information(this, "Library", "You already own this game! Check your library.");
        return;
    }

    QSqlQuery query;
    query.prepare("INSERT INTO Shopping_Cart (UserID, GameID) VALUES (:uid, :gid)");
    query.bindValue(":uid", currentLoggedInUserId);
    query.bindValue(":gid", currentGameId);
    if (query.exec()) {
        QMessageBox::information(this, "Success", "Game added to your shopping cart!");
    } else {
        qDebug() << "Cart Error:" << query.lastError().text();
    }
}

void MainWindow::updateWalletDisplay() {
    QSqlQuery query;
    query.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
    query.bindValue(":uid", currentLoggedInUserId);
    if (query.exec() && query.next()) {
        double freshBalance = query.value(0).toDouble();
        QString balanceText = QString("Balance: $%1").arg(freshBalance, 0, 'f', 2);
        ui->lbl_wallet_p2->setText(balanceText);
        ui->lbl_wallet_p4->setText(balanceText);
        ui->lbl_wallet_p2->repaint();
        ui->lbl_wallet_p4->repaint();
    }
}

void MainWindow::on_btn_add_funds_p2_clicked() {
    navigateTo(4);
}

void MainWindow::on_btn_add_funds_p4_clicked() {
    navigateTo(4);
}

void MainWindow::on_btn_back_from_billing_clicked() {
    navigateTo(1);
}

void MainWindow::loadUserGrid(const QString &searchTerm) {
    QGridLayout *gridLayout_Store = qobject_cast<QGridLayout*>(ui->container_store->layout());
    if (!gridLayout_Store) {
        gridLayout_Store = new QGridLayout(ui->container_store);
        ui->container_store->setLayout(gridLayout_Store);
    }

    QLayoutItem *item;
    while ((item = gridLayout_Store->takeAt(0)) != nullptr) {
        if (item->widget()) delete item->widget();
        delete item;
    }

    QSqlQuery query;
    if (searchTerm.isEmpty()) {
        query.prepare("SELECT GameID, Title, Developer, Genre, BasePrice, CoverImagePath FROM Games LIMIT 20");
    } else {
        query.prepare("SELECT GameID, Title, Developer, Genre, BasePrice, CoverImagePath FROM Games "
                      "WHERE Title LIKE :search OR Genre LIKE :search LIMIT 20");
        query.bindValue(":search", "%" + searchTerm + "%");
    }

    if (!query.exec()) {
        qDebug() << "Search Query Failed:" << query.lastError().text();
        return;
    }

    int row = 0, col = 0;
    while (query.next()) {
        int id        = query.value(0).toInt();
        QString title = query.value(1).toString();
        QString price = "$" + query.value(4).toString();
        QString imgPath = query.value(5).toString();

        QFrame *card = new QFrame();
        card->setFixedSize(200, 320);
        card->setStyleSheet(
            "QFrame { background-color: #2a475e; border: 1px solid #4c7894; border-radius: 8px; } "
            "QFrame:hover { border: 2px solid #66c0f4; }");

        QVBoxLayout *vbox = new QVBoxLayout(card);

        QLabel *lblImg = new QLabel();
        lblImg->setPixmap(QPixmap(imgPath).scaled(160, 160, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        lblImg->setAlignment(Qt::AlignCenter);
        lblImg->setStyleSheet("border: none;");

        QLabel *lblTitle = new QLabel("<b>" + title + "</b>");
        lblTitle->setAlignment(Qt::AlignCenter);
        lblTitle->setWordWrap(true);
        lblTitle->setStyleSheet("color: #c6d4df; border: none; font-size: 11px;");

        QLabel *lblPrice = new QLabel(price);
        lblPrice->setAlignment(Qt::AlignCenter);
        lblPrice->setStyleSheet("color: #66c0f4; font-weight: bold; border: none; font-size: 14px;");

        QPushButton *btnOpen = new QPushButton("View Details");
        btnOpen->setStyleSheet(
            "background-color: #4c6b8a; color: white; border-radius: 4px; padding: 6px;"
            "font-weight: bold;");

        vbox->addWidget(lblImg);
        vbox->addWidget(lblTitle);
        vbox->addWidget(lblPrice);
        vbox->addStretch();
        vbox->addWidget(btnOpen);

        connect(btnOpen, &QPushButton::clicked, [this, id]() {
            this->currentGameId = id;
            this->loadGameDetails(id);
            navigateTo(3);
        });

        gridLayout_Store->addWidget(card, row, col);
        col++;
        if (col >= 4) { col = 0; row++; }
    }
}

void MainWindow::on_btn_confirm_payment_clicked() {
    QString cardName = ui->line_card_name->text().trimmed();
    QString cardNum  = ui->line_card_number->text().trimmed();
    QString cvv      = ui->line_cvv->text().trimmed();
    QString expiry   = ui->line_expiry->text().trimmed();

    double amountToAdd = ui->comboBox_funds->currentText().remove("$").toDouble();

    QRegularExpression nameRegex("^[a-zA-Z\\s]+$");
    if (!nameRegex.match(cardName).hasMatch() || cardName.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Invalid Name. Please use letters only.");
        return;
    }

    if (cardNum.length() != 16) {
        QMessageBox::warning(this, "Input Error", "Card Number must be 16 digits.");
        return;
    }

    int sum = 0;
    bool alternate = false;
    for (int i = cardNum.length() - 1; i >= 0; --i) {
        int n = cardNum.mid(i, 1).toInt();
        if (alternate) {
            n *= 2;
            if (n > 9) n = (n % 10) + 1;
        }
        sum += n;
        alternate = !alternate;
    }
    if (sum % 10 != 0 || cardNum == "0000000000000000") {
        QMessageBox::critical(this, "Fraud Alert", "Invalid Credit Card Number detected!");
        return;
    }

    QStringList expiryParts = expiry.split("/");
    if (expiryParts.length() == 2) {
        int expMonth = expiryParts[0].toInt();
        int expYear  = expiryParts[1].toInt();
        QDate currentDate = QDate::currentDate();
        int currentMonth  = currentDate.month();
        int currentYear   = currentDate.year() % 100;
        if (expMonth < 1 || expMonth > 12) {
            QMessageBox::warning(this, "Input Error", "Invalid month (01-12).");
            return;
        }
        if (expYear < currentYear || (expYear == currentYear && expMonth < currentMonth)) {
            QMessageBox::critical(this, "Card Expired", "This card has expired. Please use a valid card.");
            return;
        }
    } else {
        QMessageBox::warning(this, "Input Error", "Format expiry as MM/YY.");
        return;
    }

    QRegularExpression cvvRegex("^\\d{3}$");
    if (!cvvRegex.match(cvv).hasMatch()) {
        QMessageBox::warning(this, "Input Error", "CVV must be 3 digits.");
        return;
    }

    db.transaction();
    QSqlQuery query;
    query.prepare("UPDATE Users SET WalletBalance = WalletBalance + :amt WHERE UserID = :uid");
    query.bindValue(":amt", amountToAdd);
    query.bindValue(":uid", currentLoggedInUserId);
    if (query.exec()) {
        db.commit();
        QMessageBox::information(this, "Success", QString("$%1 added to your wallet!").arg(amountToAdd, 0, 'f', 2));
        updateWalletDisplay();
        navigateTo(1);
        ui->line_card_number->clear();
        ui->line_cvv->clear();
    } else {
        db.rollback();
        QMessageBox::critical(this, "Error", "Database failed to process payment.");
    }
}

void MainWindow::loadLibraryGrid() {
    if (ui->gridLayout_library->layout() != nullptr) {
        QLayoutItem* item;
        while ((item = ui->gridLayout_library->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->setParent(nullptr);
                delete item->widget();
            }
            delete item;
        }
    }

    QSqlQuery query;
    query.prepare("SELECT g.Title, g.CoverImagePath FROM Games g "
                  "JOIN User_Licenses l ON g.GameID = l.GameID WHERE l.UserID = :uid");
    query.bindValue(":uid", currentLoggedInUserId);

    int row = 0, col = 0;
    if (query.exec()) {
        while (query.next()) {
            QString title   = query.value(0).toString();
            QString imgPath = query.value(1).toString();

            QFrame *card = new QFrame();
            card->setFixedSize(160, 240);
            card->setStyleSheet("background-color: #2a475e; border-radius: 12px; color: #c6d4df;");

            QVBoxLayout *vbox = new QVBoxLayout(card);

            QLabel *lblImg = new QLabel();
            QPixmap pix(imgPath);
            if (!pix.isNull()) {
                lblImg->setPixmap(pix.scaled(130, 150, Qt::KeepAspectRatio, Qt::SmoothTransformation));
            } else {
                lblImg->setText("No Image");
            }
            lblImg->setAlignment(Qt::AlignCenter);

            QLabel *lblTitle = new QLabel(title);
            lblTitle->setAlignment(Qt::AlignCenter);
            lblTitle->setWordWrap(true);
            lblTitle->setStyleSheet("color: #c6d4df;");

            QPushButton *btnPlay = new QPushButton("PLAY");
            btnPlay->setStyleSheet("background-color: #4c6b8a; color: white; font-weight: bold;");

            vbox->addWidget(lblImg);
            vbox->addWidget(lblTitle);
            vbox->addWidget(btnPlay);

            ui->gridLayout_library->addWidget(card, row, col);
            col++;
            if (col >= 2) { col = 0; row++; }
        }
    } else {
        qDebug() << "Library Query Error:" << query.lastError().text();
    }
}

void MainWindow::on_btn_checkout_clicked() {
    QSqlQuery cleanCart;
    cleanCart.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid AND GameID IN "
                      "(SELECT GameID FROM User_Licenses WHERE UserID = :uid)");
    cleanCart.bindValue(":uid", currentLoggedInUserId);
    cleanCart.exec();

    QSqlQuery totalQuery;
    totalQuery.prepare("SELECT SUM(g.BasePrice) FROM Games g "
                       "JOIN Shopping_Cart c ON g.GameID = c.GameID WHERE c.UserID = :uid");
    totalQuery.bindValue(":uid", currentLoggedInUserId);
    double total = 0;
    if (totalQuery.exec() && totalQuery.next()) {
        total = totalQuery.value(0).toDouble();
    }

    if (total <= 0) {
        QMessageBox::information(this, "Checkout", "Your cart is empty or you already own these games!");
        loadUserHub();
        return;
    }

    QSqlQuery q;
    q.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
    q.bindValue(":uid", currentLoggedInUserId);
    if (q.exec() && q.next()) {
        double currentBalance = q.value(0).toDouble();
        if (currentBalance < total) {
            QMessageBox::warning(this, "Funds",
                QString("Insufficient balance! You need $%1 but only have $%2.")
                .arg(total, 0, 'f', 2).arg(currentBalance, 0, 'f', 2));
            return;
        }
    }

    db.transaction();
    bool ok = true;

    QSqlQuery upd;
    upd.prepare("UPDATE Users SET WalletBalance = WalletBalance - :t WHERE UserID = :uid");
    upd.bindValue(":t", total);
    upd.bindValue(":uid", currentLoggedInUserId);
    if (!upd.exec()) ok = false;

    QSqlQuery lic;
    lic.prepare("INSERT IGNORE INTO User_Licenses (UserID, GameID, PurchaseDate) "
                "SELECT UserID, GameID, CURDATE() FROM Shopping_Cart WHERE UserID = :uid");
    lic.bindValue(":uid", currentLoggedInUserId);
    if (!lic.exec()) ok = false;

    QSqlQuery del;
    del.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid");
    del.bindValue(":uid", currentLoggedInUserId);
    if (!del.exec()) ok = false;

    if (ok) {
        db.commit();
        QMessageBox::information(this, "Success", "Purchase successful! Games added to your Library.");
        loadUserHub();
    } else {
        db.rollback();
        QMessageBox::critical(this, "Error", "Database transaction failed. No money was deducted.");
    }
}

void MainWindow::on_btn_go_to_hub_clicked()
{
    navigateTo(5);
    loadUserHub();
}

void MainWindow::loadUserHub() {
    updateWalletDisplay();

    ui->table_cart->setRowCount(0);
    ui->table_cart->setColumnCount(2);
    ui->table_cart->setHorizontalHeaderLabels({"Game Title", "Price"});
    ui->table_cart->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->table_cart->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->table_cart->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->table_cart->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    QSqlQuery cartQuery;
    cartQuery.prepare("SELECT g.Title, g.BasePrice FROM Games g "
                      "JOIN Shopping_Cart c ON g.GameID = c.GameID "
                      "WHERE c.UserID = :uid");
    cartQuery.bindValue(":uid", currentLoggedInUserId);

    int row = 0;
    double total = 0;
    if (cartQuery.exec()) {
        while (cartQuery.next()) {
            ui->table_cart->insertRow(row);
            ui->table_cart->setItem(row, 0, new QTableWidgetItem(cartQuery.value(0).toString()));
            double price = cartQuery.value(1).toDouble();
            ui->table_cart->setItem(row, 1, new QTableWidgetItem(QString("$%1").arg(price, 0, 'f', 2)));
            total += price;
            row++;
        }
    }
    ui->lbl_total_cart->setText(QString("Total: $%1").arg(total, 0, 'f', 2));
    loadLibraryGrid();
}

void MainWindow::on_btn_to_store_clicked()
{
    navigateTo(1);
    loadUserGrid();
}

void MainWindow::on_btn_remove_selected_clicked() {
    int currentRow = ui->table_cart->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Selection Error", "Please select a game from the cart to remove it.");
        return;
    }
    if (!ui->table_cart->item(currentRow, 0)) return;
    QString gameTitle = ui->table_cart->item(currentRow, 0)->text();

    QSqlQuery query;
    query.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid AND GameID = "
                  "(SELECT GameID FROM Games WHERE Title = :title LIMIT 1)");
    query.bindValue(":uid", currentLoggedInUserId);
    query.bindValue(":title", gameTitle);
    if (query.exec()) {
        loadUserHub();
    } else {
        qDebug() << "Remove Error:" << query.lastError().text();
        QMessageBox::critical(this, "Database Error", "Could not remove the item from the database.");
    }
}

void MainWindow::on_btn_clear_all_clicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Empty Cart",
        "Are you sure you want to remove all games from your cart?",
        QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        QSqlQuery query;
        query.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid");
        query.bindValue(":uid", currentLoggedInUserId);
        if (query.exec()) {
            loadUserHub();
        } else {
            qDebug() << "Delete failed:" << query.lastError().text();
            QMessageBox::critical(this, "Error", "Could not clear the cart. Database error.");
        }
    }
}

void MainWindow::setupAdminPageDynamic() {
    if (ui->page_3->layout()) {
        QLayout* oldLayout = ui->page_3->layout();
        QLayoutItem* item;
        while ((item = oldLayout->takeAt(0)) != nullptr) {
            delete item;
        }
        delete oldLayout;
    }

    QVBoxLayout *mainLayout = new QVBoxLayout(ui->page_3);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(10);

    QHBoxLayout *topBar = new QHBoxLayout();
    QLabel *adminTitle = new QLabel("ADMIN: STORE MANAGEMENT");
    adminTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #66c0f4;");

    QPushButton *btnAdd = new QPushButton("+ Add Game");
    btnAdd->setFixedSize(120, 35);
    btnAdd->setStyleSheet("background-color: #4c6b8a; color: white; font-weight: bold; border-radius: 4px;");

    topBar->addWidget(adminTitle);
    topBar->addStretch();
    topBar->addWidget(btnAdd);

    if (!table_admin_games) table_admin_games = new QTableWidget();
    table_admin_games->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    table_admin_games->setColumnCount(4);
    table_admin_games->setHorizontalHeaderLabels({"ID", "Title", "Genre", "Price"});
    table_admin_games->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_admin_games->setStyleSheet("background-color: #2a475e; color: #c6d4df;");

    QHBoxLayout *actionBar = new QHBoxLayout();
    QPushButton *btnDelete = new QPushButton("DELETE SELECTED GAME");
    btnDelete->setFixedHeight(40);
    btnDelete->setStyleSheet("background-color: #c0392b; color: white; font-weight: bold; border-radius: 4px;");
    actionBar->addWidget(btnDelete);

    mainLayout->addLayout(topBar);
    mainLayout->addWidget(table_admin_games);
    mainLayout->addLayout(actionBar);

    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::on_btn_delete_game_clicked);
    connect(btnAdd, &QPushButton::clicked, this, [this](){
        bool ok;
        QString title = QInputDialog::getText(this, "Admin", "Game Title:", QLineEdit::Normal, "", &ok);
        if (ok && !title.isEmpty()) {
            QSqlQuery q;
            q.prepare("INSERT INTO Games (Title, BasePrice, Genre) VALUES (:t, 59.99, 'Action')");
            q.bindValue(":t", title);
            if (q.exec()) loadAdminTable();
        }
    });
}

void MainWindow::on_btn_delete_game_clicked() {
    int row = table_admin_games->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Select", "Please select a game to delete.");
        return;
    }
    QString id    = table_admin_games->item(row, 0)->text();
    QString title = table_admin_games->item(row, 1)->text();
    if (QMessageBox::Yes == QMessageBox::question(this, "Confirm",
        "Are you sure you want to delete '" + title + "'?\nThis will remove it from the store permanently.",
        QMessageBox::Yes | QMessageBox::No)) {
        QSqlQuery q;
        q.prepare("DELETE FROM Games WHERE GameID = :id");
        q.bindValue(":id", id);
        if (q.exec()) {
            QMessageBox::information(this, "Deleted", "Game successfully removed.");
            loadAdminTable();
        } else {
            qDebug() << "Delete Error:" << q.lastError().text();
            QMessageBox::critical(this, "Database Error",
                "Could not delete game. It may be linked to existing user licenses.");
        }
    }
}
