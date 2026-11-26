#pragma once

#include "models/User.h"
#include "services/AdminService.h"
#include "services/AuthService.h"
#include "services/BillingService.h"
#include "services/StoreService.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

/**
 * @brief Main controller for GameVault Store's 6-page stacked interface.
 *
 * Pages:
 *   0 : Login / Sign Up
 *   1 : Storefront Catalog
 *   2 : Admin Console
 *   3 : Game Details & Reviews
 *   4 : Billing / Add Funds
 *   5 : User Hub (Cart & Owned Library)
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    /// Exposed for automated screenshot / UI verification
    void switchToPage(int index);

private slots:
    // Auth
    void on_btn_login_clicked();
    void on_btn_signup_clicked();
    void logout();

    // Storefront
    void refreshStoreGrid();
    void on_btn_add_funds_p2_clicked();
    void on_btn_go_to_hub_clicked();

    // Admin
    void loadAdminTable();
    void on_btn_admin_add_clicked();
    void on_btn_admin_edit_clicked();
    void on_btn_delete_game_clicked();
    void on_btn_admin_refresh_clicked();

    // Game Details
    void openGameDetails(int gameId);
    void on_btn_back_to_page_clicked();
    void on_btn_purchase_clicked();
    void on_btn_add_to_cart_clicked();
    void on_btn_add_funds_p4_clicked();
    void on_btn_hub_p4_clicked();

    // Billing
    void on_btn_confirm_payment_clicked();
    void on_btn_back_from_billing_clicked();

    // User Hub
    void loadUserHub();
    void on_btn_checkout_clicked();
    void on_btn_remove_selected_clicked();
    void on_btn_clear_all_clicked();
    void on_btn_to_store_clicked();

private:
    Ui::MainWindow *ui;

    AuthService m_authService;
    StoreService m_storeService;
    BillingService m_billingService;
    AdminService m_adminService;

    User m_currentUser;
    int m_currentGameId = -1;
    int m_billingReturnPage = 1;

    void updateWalletDisplay();
    void updateCartBadge();
    void loadLibraryGrid();
};
