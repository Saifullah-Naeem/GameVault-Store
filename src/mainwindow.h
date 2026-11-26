#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtSql>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDebug>
#include <QMessageBox>
#include <QRegularExpression>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QGridLayout>
#include <QScrollArea>
#include <QFrame>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @brief MainWindow - The central controller for GameVault Store.
 *
 * Manages a 6-page stacked-widget UI:
 *   Page 0: Login / Sign Up
 *   Page 1: Store Front (game grid + search)
 *   Page 2: Admin Panel
 *   Page 3: Game Detail View
 *   Page 4: Billing / Add Funds
 *   Page 5: User Hub (Cart + Library)
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Authentication
    void on_btn_login_clicked();
    void on_btn_signup_clicked();
    void updateWalletDisplay();

    // Page 1: Store Front
    void loadUserGrid(const QString &searchTerm = QString());
    void on_btn_add_funds_p2_clicked();
    void on_btn_go_to_hub_clicked();

    // Page 2: Admin Panel
    void setupAdminPageDynamic();
    void loadAdminTable();
    void on_btn_delete_game_clicked();

    // Page 3: Game Details
    void loadGameDetails(int gameId);
    void on_btn_back_to_page_clicked();
    void on_btn_buy_clicked();
    void on_pushButton_clicked();
    void on_pushButton_2_clicked();
    void on_btn_add_funds_p4_clicked();

    // Page 4: Billing
    void on_btn_confirm_payment_clicked();
    void on_btn_back_from_billing_clicked();

    // Page 5: User Hub
    void loadUserHub();
    void loadLibraryGrid();
    void on_btn_checkout_clicked();
    void on_btn_remove_selected_clicked();
    void on_btn_clear_all_clicked();
    void on_btn_to_store_clicked();

private:
    Ui::MainWindow *ui;
    QSqlDatabase db;
    QTableWidget *table_admin_games = nullptr;

    int currentLoggedInUserId = -1;
    int currentGameId         = -1;

    // Helpers
    void connectDatabase();
    void navigateTo(int pageIndex);
};

#endif // MAINWINDOW_H
