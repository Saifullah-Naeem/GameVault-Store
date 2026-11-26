# GameVault Store

[![Qt](https://img.shields.io/badge/Qt-6%20%7C%205-41CD52?style=flat-square&logo=qt&logoColor=white)](https://www.qt.io/)
[![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![MySQL](https://img.shields.io/badge/MySQL-8.0-4479A1?style=flat-square&logo=mysql&logoColor=white)](https://www.mysql.com/)
[![CMake](https://img.shields.io/badge/CMake-3.16%2B-064F8C?style=flat-square&logo=cmake&logoColor=white)](https://cmake.org/)
[![License](https://img.shields.io/badge/License-MIT-yellow?style=flat-square)](LICENSE)

Desktop digital game storefront built with Qt (C++17) and MySQL. Supports account login and registration, browsing and filtering the game catalog, viewing details and system requirements, wallet top-ups with card validation, atomic cart checkout, an owned-game library, and an admin catalog manager.

## Screenshots

### Login and Registration
Centered sign-in screen backed by the `Users` table with masked password fields, Enter-to-submit handling, role routing (`User` or `Admin`), and new account signup with SHA-256 hashing.

![Login and Registration](docs/screenshots/01_login.png)

### Storefront Catalog
Main catalog grid rendered with `GameCardWidget`. Includes real-time search across title, genre, and developer, a genre filter dropdown, live wallet balance, cart item counter, and `IN LIBRARY` badges on already-owned games.

![Storefront Catalog](docs/screenshots/02_storefront.png)

### Game Details — Overview and Screenshots
Upper section of the scrollable game page displaying cover artwork, pricing, release metadata, synopsis, purchase/cart buttons, and a 2x2 screenshot gallery loaded from bundled Qt resources.

![Game Details Overview](docs/screenshots/03_game_details.png)

### Game Details — System Requirements and Reviews
Lower section of the game page containing minimum and recommended hardware specifications alongside player reviews loaded from the `Reviews` table.

![Game Details Requirements and Reviews](docs/screenshots/03b_game_details_reqs.png)

### Cart and Personal Library
Split workspace where customers review cart items, see the live checkout total, remove individual titles, run atomic single-transaction checkout, and browse purchased games in their library.

![Cart and Personal Library](docs/screenshots/05_user_hub.png)

### Wallet Top-Up (Billing)
Wallet funding view that validates cardholder name format, 16-digit Luhn checksum, `MM/YY` expiry date, and 3-digit CVV before crediting `WalletBalance` and recording the transaction.

![Wallet Top-Up](docs/screenshots/04_billing.png)

### Admin Catalog Console
Admin view listing all catalog entries in a sortable table with actions to create, edit, or delete games via `GameEditorDialog`.

![Admin Catalog Console](docs/screenshots/06_admin_panel.png)

## Architecture

The codebase separates UI widgets, domain services, database access, and plain data models:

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
│   ├── main.cpp                      # Entry point and QSS theme loader
│   ├── models/
│   │   ├── Game.h                    # Game catalog struct
│   │   ├── User.h                    # Authenticated user session struct
│   │   └── Review.h                  # Review, CartItem, and LibraryItem structs
│   ├── database/
│   │   └── DatabaseManager.h/.cpp    # Singleton MySQL connection wrapper
│   ├── services/
│   │   ├── AuthService.h/.cpp        # Login, signup, SHA-256 hashing, wallet refresh
│   │   ├── StoreService.h/.cpp       # Search, cart management, checkout, library, reviews
│   │   ├── BillingService.h/.cpp     # Luhn/expiry/CVV checks and wallet top-up
│   │   └── AdminService.h/.cpp       # Catalog CRUD operations
│   └── ui/
│       ├── MainWindow.h/.cpp/.ui     # Stacked main window controller
│       ├── GameCardWidget.h/.cpp     # Reusable storefront/library card widget
│       └── GameEditorDialog.h/.cpp   # Modal game editor for admins
├── assets/
│   ├── styles/theme.qss              # Dark theme stylesheet
│   └── images/Games_FrontPage/       # Bundled cover art and screenshots
├── database/
│   └── schema.sql                    # PureGameStorefrontDB schema and seed data
├── docs/
│   └── screenshots/                  # Application screenshots
├── tests/
│   └── test_billing.cpp              # Billing validation and password hashing tests
├── CMakeLists.txt
├── resources.qrc
├── LICENSE
└── README.md
```

## Database Schema

Schema file: [`database/schema.sql`](database/schema.sql) (database name: `PureGameStorefrontDB`).

| Table | Purpose |
|---|---|
| `Users` | Accounts (`UserID`, `Username`, `PasswordHash`, `Role`, `WalletBalance`) |
| `Games` | Titles, genres, pricing, descriptions, resource paths, and system requirements |
| `Shopping_Cart` | Per-user queued items awaiting checkout |
| `User_Licenses` | Purchased ownership records with `UNIQUE(UserID, GameID)` |
| `Transactions` | Wallet top-up and checkout ledger |
| `Reviews` | User reviews and recommendation flags |
| `Wishlist` | Saved wishlist entries |

## Build and Run

### 1. Install Dependencies (Ubuntu / Debian)
```bash
sudo apt update
sudo apt install cmake g++ qt6-base-dev libqt6sql6-mysql mysql-server
```
Qt 5 is also supported (`qtbase5-dev` and `libqt5sql5-mysql`).

### 2. Import the Database
```bash
mysql -u root -p -e "CREATE DATABASE IF NOT EXISTS PureGameStorefrontDB;"
mysql -u root -p PureGameStorefrontDB < database/schema.sql
```

### 3. Configure Database Credentials
Credentials are read from environment variables (or an optional gitignored `config.ini` in the runtime directory):

```bash
export GAMEVAULT_DB_HOST=127.0.0.1
export GAMEVAULT_DB_PORT=3306
export GAMEVAULT_DB_NAME=PureGameStorefrontDB
export GAMEVAULT_DB_USER=root
export GAMEVAULT_DB_PASS=your_mysql_password
```

### 4. Build and Run Tests
```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --parallel
ctest --output-on-failure
```

### 5. Launch
```bash
./GameVaultStore
```

## Seeded Demo Accounts

Included in [`database/schema.sql`](database/schema.sql):

| Role | Username | Password |
|---|---|---|
| Admin | `StoreAdmin` | `admin_hash_xyz` |
| Customer | `falcon@Falcon` | `user_hash_123` |
| Customer | `casual_buyer` | `user_hash_456` |

Newly registered accounts store SHA-256 password hashes; legacy seed rows remain accepted for demo login.

## License

[MIT](LICENSE)
