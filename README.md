<div align="center">

# 🎮 GameVault Store

**A Steam-inspired desktop game storefront built with Qt/C++ and MySQL**

[![Qt](https://img.shields.io/badge/Qt-6%2F5-41CD52?style=for-the-badge&logo=qt&logoColor=white)](https://www.qt.io/)
[![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)](https://isocpp.org/)
[![MySQL](https://img.shields.io/badge/MySQL-8.0-4479A1?style=for-the-badge&logo=mysql&logoColor=white)](https://www.mysql.com/)
[![License](https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-blue?style=for-the-badge)]()

</div>

---

## 📖 About

GameVault Store is a full-featured desktop game storefront application that replicates the core experience of platforms like Steam. Built entirely in **Qt/C++** with a **MySQL** backend, it features user authentication, a dynamic game library, a shopping cart, billing with Luhn validation, and an admin management panel — all wrapped in a sleek **Steam-inspired dark theme**.

---

## ✨ Features

| Feature | Description |
|---|---|
| 🔐 **Authentication** | Login & Sign Up with role-based access (User / Admin) |
| 🏪 **Store Front** | Responsive game grid with real-time search filtering |
| 🕹️ **Game Details** | Full detail view with cover art, screenshots, description & system requirements |
| 🛒 **Shopping Cart** | Add/remove games, view total, single-item or bulk removal |
| 💳 **Billing System** | Credit card form with Luhn algorithm validation & expiry date checking |
| 💰 **Wallet System** | Add funds via card, real-time balance display across all pages |
| 📚 **User Library** | Grid view of all purchased games with play buttons |
| 🛡️ **Admin Panel** | Dynamically generated admin table to add/delete games |
| 🎨 **Dark Theme** | Steam-inspired QSS stylesheet with #1b2838 navy + #66c0f4 accent palette |
| 🗄️ **SQL Transactions** | Atomic purchases using `db.transaction()` / `db.commit()` / `db.rollback()` |

---

## 📸 Screenshots

> Screenshots are stored in [`docs/screenshots/`](docs/screenshots/).
> _To add screenshots, run the app, capture pages, and place `.png` files in that directory._

| Login Page | Store Front | Game Detail |
|:---:|:---:|:---:|
| _(see docs/screenshots/)_ | _(see docs/screenshots/)_ | _(see docs/screenshots/)_ |

| Shopping Cart | Billing | Admin Panel |
|:---:|:---:|:---:|
| _(see docs/screenshots/)_ | _(see docs/screenshots/)_ | _(see docs/screenshots/)_ |

---

## 🏗️ Project Structure

```
GameVault-Store/
├── src/
│   ├── main.cpp              # App entry point, loads QSS theme
│   ├── mainwindow.cpp        # All business logic (login, store, cart, billing)
│   ├── mainwindow.h          # Class declaration, slot signatures
│   └── mainwindow.ui         # Qt Designer UI file (6-page stacked widget)
├── assets/
│   ├── styles/
│   │   └── theme.qss         # Steam-inspired dark theme stylesheet
│   └── images/
│       └── Games_FrontPage/  # Game cover art & screenshots (jpg/png)
├── database/
│   └── schema.sql            # Full MySQL schema with table definitions
├── docs/
│   └── screenshots/          # App screenshots for README
├── CMakeLists.txt            # CMake build configuration
├── resources.qrc             # Qt resource file (images + stylesheet)
├── .gitignore
└── README.md
```

---

## 🗄️ Database Schema

The application uses a **MySQL** database named `PureGameStorefrontDB` with the following tables:

```mermaid
erDiagram
    Users {
        int UserID PK
        varchar Username
        varchar PasswordHash
        varchar Role
        decimal WalletBalance
        datetime AccountCreated
    }
    Games {
        int GameID PK
        varchar Title
        varchar Developer
        varchar Publisher
        varchar Genre
        decimal BasePrice
        date ReleaseDate
        text Description
        varchar CoverImagePath
        text MinRequirements
        text RecRequirements
    }
    User_Licenses {
        int LicenseID PK
        int UserID FK
        int GameID FK
        date PurchaseDate
    }
    Shopping_Cart {
        int CartID PK
        int UserID FK
        int GameID FK
        datetime AddedDate
    }
    Transactions {
        int TransactionID PK
        int UserID FK
        decimal TotalAmount
        varchar PaymentMethod
        datetime TransactionDate
    }
    Reviews {
        int ReviewID PK
        int GameID FK
        int UserID FK
        tinyint IsRecommended
        text ReviewText
        datetime ReviewDate
    }
    Wishlist {
        int WishlistID PK
        int UserID FK
        int GameID FK
        datetime AddedDate
    }
    Users ||--o{ User_Licenses : owns
    Games ||--o{ User_Licenses : licensed_in
    Users ||--o{ Shopping_Cart : has
    Games ||--o{ Shopping_Cart : in
    Users ||--o{ Transactions : makes
    Users ||--o{ Reviews : writes
    Games ||--o{ Reviews : receives
    Users ||--o{ Wishlist : saves
    Games ||--o{ Wishlist : in
```

---

## 🚀 Prerequisites

Before building, ensure you have:

- **Qt 5.15+** or **Qt 6.x** (with SQL module)
- **CMake 3.5+**
- **MySQL Server 8.0+**
- **Qt MySQL driver** (`libqt6sql-mysql` / `libqt5sql5-mysql`)
- **GCC / Clang / MSVC** with C++17 support

### Install Qt MySQL driver (Ubuntu/Debian)

```bash
sudo apt install libqt6-sql-mysql   # Qt6
# or
sudo apt install libqt5sql5-mysql   # Qt5
```

---

## 🔧 Build Instructions

### 1. Clone the repository

```bash
git clone https://github.com/Saifullah-Naeem/GameVault-Store.git
cd GameVault-Store
```

### 2. Set up the database

```bash
mysql -u root -p < database/schema.sql
```

### 3. Configure database credentials _(see Configuration section)_

### 4. Build with CMake

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --parallel
```

Or open the project in **Qt Creator** by selecting `CMakeLists.txt`.

### 5. Run

```bash
./GameVaultStore      # Linux
GameVaultStore.exe    # Windows
```

---

## ⚙️ Configuration

> [!IMPORTANT]
> You **must** update the database credentials before building.

Open [`src/mainwindow.cpp`](src/mainwindow.cpp) and find the `connectDatabase()` function:

```cpp
void MainWindow::connectDatabase()
{
    db = QSqlDatabase::addDatabase("QMYSQL");
    db.setHostName("127.0.0.1");        // Your MySQL host
    db.setUserName("root");             // Your MySQL username
    db.setPassword("YOUR_PASSWORD");    // ← Change this!
    db.setDatabaseName("PureGameStorefrontDB");
    ...
}
```

> [!TIP]
> For production use, store credentials in environment variables or a config file (and add it to `.gitignore`) rather than hardcoding them.

> [!NOTE]
> The database name `PureGameStorefrontDB` can also be changed here if you renamed it during schema import.

---

## 🧭 Application Pages

The app uses a **QStackedWidget** with 6 pages:

| Index | Page | Description |
|:---:|---|---|
| 0 | **Login / Sign Up** | Credential entry, role-based routing |
| 1 | **Store Front** | Game grid, real-time search bar, wallet display |
| 2 | **Admin Panel** | Game table, add/delete game controls |
| 3 | **Game Detail** | Cover, screenshots, description, buy & cart buttons |
| 4 | **Billing** | Add funds via credit card with full validation |
| 5 | **User Hub** | Shopping cart table + owned games library grid |

---

## 🤝 Contributing

Contributions are welcome! Please:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/my-feature`)
3. Commit your changes (`git commit -m 'feat: add my feature'`)
4. Push to the branch (`git push origin feature/my-feature`)
5. Open a Pull Request

Please follow the existing code style and ensure no credentials are committed.

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

## 👨‍💻 Author

**Saifullah Naeem**  
📧 GitHub: [@Saifullah-Naeem](https://github.com/Saifullah-Naeem)

---

<div align="center">

_Built with ❤️ using Qt, C++, and MySQL_

</div>
