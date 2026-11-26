<div align="center">

# 🎮 GameVault Store

**A Steam-inspired desktop digital game storefront built with Qt 6 / C++17 and MySQL**

[![Qt](https://img.shields.io/badge/Qt-6%20%7C%205-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![C++](https://img.shields.io/badge/C++-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![MySQL](https://img.shields.io/badge/MySQL-8.0-4479A1?style=for-the-badge&logo=mysql&logoColor=white)](https://www.mysql.com/)
[![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C?style=for-the-badge&logo=cmake&logoColor=white)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)](LICENSE)

*A full-featured, multi-page PC game store desktop application with layered MVC/service architecture, transactional wallet & cart checkout, admin catalog management, and a responsive Steam-inspired dark theme.*

</div>

---

## 📸 Application Screenshots

### 🏪 Storefront & Catalog Search
Live search by title/genre/developer, genre filtering, ownership badges (`✓ IN LIBRARY`), wallet balance, and cart count badge.
![GameVault Storefront](docs/screenshots/02_storefront.png)

### 🎮 Game Details, Screenshots, Requirements & Reviews
Responsive scrollable detail view featuring cover art, metadata, 2×2 screenshot gallery, system requirements, and community reviews.
![Game Details Top](docs/screenshots/03_game_details.png)
![Game Details Requirements and Reviews](docs/screenshots/03b_game_details_reqs.png)

### 🛒 User Hub — Shopping Cart & Game Library
Split workspace with live cart total, item removal, atomic checkout, and owned-game library cards with launch support.
![User Hub](docs/screenshots/05_user_hub.png)

<details>
<summary>📷 View Login, Billing & Admin Console Screenshots</summary>

#### 🔐 Login & Sign Up
![Login Screen](docs/screenshots/01_login.png)

#### 💳 Add Wallet Funds (Luhn + Expiry + CVV Validation)
![Billing Screen](docs/screenshots/04_billing.png)

#### ⚙️ Admin Catalog Console (Add / Edit / Delete Games)
![Admin Console](docs/screenshots/06_admin_panel.png)

</details>

---

## ✨ Key Features

| Feature | Details |
|---|---|
| 🔐 **Authentication** | Login & registration with SHA-256 password hashing (plus legacy seed compatibility) and role-based routing (`User` / `Admin`). |
| 🏪 **Storefront Grid** | Responsive scrollable `GameCardWidget` grid with live search, genre filter combo box, and `✓ IN LIBRARY` ownership indicators. |
| 🎮 **Game Details** | Full description, developer/publisher/release metadata, 4-image gallery, minimum/recommended specs, and `Reviews` feed. |
| 🛒 **Cart & Atomic Checkout** | Add to cart (duplicate/ownership guarded), remove/clear items, and single-transaction checkout updating `Users`, `Transactions`, and `User_Licenses`. |
| 📚 **Personal Library** | Visual card grid of purchased titles with purchase dates and game launch trigger. |
| 💳 **Wallet Billing** | Cardholder name regex, 16-digit **Luhn checksum**, `MM/YY` expiry check, and 3-digit CVV validation before crediting `WalletBalance`. |
| ⚙️ **Admin Console** | Full catalog table with modal `GameEditorDialog` for creating/editing game entries and safe deletion with FK protection. |
| 🌑 **Steam-Inspired Dark UI** | Clean QSS stylesheet (`assets/styles/theme.qss`) and responsive Qt layouts across all 6 pages. |

---

## 🏗️ Project Architecture

GameVault Store separates **UI**, **Business Services**, **Database Connection**, and **Domain Models** cleanly:

```mermaid
flowchart LR
    UI["src/ui/\nMainWindow, GameCardWidget, GameEditorDialog"] --> Services["src/services/\nAuthService, StoreService, BillingService, AdminService"]
    Services --> Models["src/models/\nGame, User, Review, CartItem, LibraryItem"]
    Services --> DB["src/database/\nDatabaseManager"]
    DB --> MySQL[("MySQL 8\nPureGameStorefrontDB")]
```

```
GameVault-Store/
├── src/
│   ├── main.cpp                      # Application bootstrap & QSS loader
│   ├── models/
│   │   ├── Game.h                    # Game catalog entity
│   │   ├── User.h                    # Authenticated session entity
│   │   └── Review.h                  # Review, CartItem, LibraryItem structs
│   ├── database/
│   │   ├── DatabaseManager.h/.cpp    # Singleton MySQL connection (env + config.ini)
│   ├── services/
│   │   ├── AuthService.h/.cpp        # Login, signup, SHA-256 hashing, wallet lookup
│   │   ├── StoreService.h/.cpp       # Catalog, search, cart, atomic checkout, library, reviews
│   │   ├── BillingService.h/.cpp     # Luhn/expiry/CVV validation & wallet top-up
│   │   └── AdminService.h/.cpp       # Admin CRUD operations on Games
│   └── ui/
│       ├── MainWindow.h/.cpp/.ui     # 6-page stacked UI controller
│       ├── GameCardWidget.h/.cpp     # Reusable card component for Storefront & Library
│       └── GameEditorDialog.h/.cpp   # Modal Add/Edit game dialog for Admins
├── assets/
│   ├── styles/theme.qss              # Steam-inspired dark stylesheet
│   └── images/Games_FrontPage/       # 50 bundled cover & screenshot assets
├── database/
│   └── schema.sql                    # Full MySQL schema + seed data
├── tests/
│   └── test_billing.cpp              # Unit tests for card validation & password hashing
├── docs/
│   └── screenshots/                  # Application screenshots
├── CMakeLists.txt
├── resources.qrc
├── config.ini.example
├── LICENSE
└── README.md
```

---

## 🗄️ Database Schema

Database name: `PureGameStorefrontDB` ([`database/schema.sql`](database/schema.sql))

| Table | Purpose |
|---|---|
| `Users` | User accounts (`UserID`, `Username`, `PasswordHash`, `Role`, `WalletBalance`) |
| `Games` | Catalog metadata, pricing, descriptions, resource paths, and system specs |
| `Shopping_Cart` | Active per-user shopping cart items |
| `User_Licenses` | Purchased game ownership records (`UNIQUE(UserID, GameID)`) |
| `Transactions` | Wallet top-up and purchase ledger |
| `Reviews` | User game reviews and recommendation flags |
| `Wishlist` | Saved wishlist entries |

---

## ⚙️ Prerequisites & Build

### 1. Install Dependencies (Ubuntu / Debian)
```bash
sudo apt update
sudo apt install cmake g++ qt6-base-dev libqt6sql6-mysql mysql-server
```
*(Qt 5 is also supported via `qtbase5-dev` and `libqt5sql5-mysql`.)*

### 2. Import the Database Schema
```bash
mysql -u root -p -e "CREATE DATABASE IF NOT EXISTS PureGameStorefrontDB;"
mysql -u root -p PureGameStorefrontDB < database/schema.sql
```

### 3. Configure Database Credentials
Never hardcode credentials in source files. Either copy `config.ini.example` to `config.ini` in the working/build directory:
```bash
cp config.ini.example config.ini
# Edit config.ini with your MySQL username & password
```
Or pass environment variables at runtime:
```bash
export GAMEVAULT_DB_HOST=127.0.0.1
export GAMEVAULT_DB_PORT=3306
export GAMEVAULT_DB_NAME=PureGameStorefrontDB
export GAMEVAULT_DB_USER=root
export GAMEVAULT_DB_PASS=your_mysql_password
```

### 4. Build & Run Tests
```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --parallel
ctest --output-on-failure
```

### 5. Launch the App
```bash
./GameVaultStore
```

---

## 🔑 Seeded Demo Accounts

From [`database/schema.sql`](database/schema.sql):

| Role | Username | Password |
|---|---|---|
| Admin | `StoreAdmin` | `admin_hash_xyz` |
| Customer | `falcon@Falcon` | `user_hash_123` |
| Customer | `casual_buyer` | `user_hash_456` |

> Note: Newly created accounts via **Create New Account** automatically store SHA-256 password hashes; legacy seeded demo accounts remain compatible for quick testing.

---

## 📄 License

Licensed under the [MIT License](LICENSE).

---

<div align="center">

Built by **Saifullah Naeem** ([@Saifullah-Naeem](https://github.com/Saifullah-Naeem))

</div>
