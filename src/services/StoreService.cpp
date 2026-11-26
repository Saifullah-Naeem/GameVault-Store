#include "StoreService.h"
#include "database/DatabaseManager.h"

#include <QSet>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

namespace {

QSet<int> fetchOwnedIds(int userId)
{
    QSet<int> owned;
    if (userId <= 0) return owned;
    QSqlQuery q;
    q.prepare("SELECT GameID FROM User_Licenses WHERE UserID = :uid");
    q.bindValue(":uid", userId);
    if (q.exec()) {
        while (q.next())
            owned.insert(q.value(0).toInt());
    }
    return owned;
}

} // namespace

QList<Game> StoreService::fetchGames(int userId, const QString &searchTerm, const QString &genreFilter)
{
    QList<Game> games;
    const QSet<int> owned = fetchOwnedIds(userId);

    QString sql = "SELECT GameID, Title, Developer, Publisher, Genre, BasePrice, CoverImagePath "
                  "FROM Games WHERE 1=1";
    const QString trimmedSearch = searchTerm.trimmed();
    const bool hasSearch = !trimmedSearch.isEmpty();
    const bool hasGenre = !genreFilter.isEmpty() && genreFilter != "All Genres";

    if (hasSearch)
        sql += " AND (Title LIKE :search OR Genre LIKE :search OR Developer LIKE :search)";
    if (hasGenre)
        sql += " AND Genre = :genre";
    sql += " ORDER BY GameID ASC";

    QSqlQuery query;
    query.prepare(sql);
    if (hasSearch)
        query.bindValue(":search", "%" + trimmedSearch + "%");
    if (hasGenre)
        query.bindValue(":genre", genreFilter);

    if (!query.exec())
        return games;

    while (query.next()) {
        Game g;
        g.id = query.value(0).toInt();
        g.title = query.value(1).toString();
        g.developer = query.value(2).toString();
        g.publisher = query.value(3).toString();
        g.genre = query.value(4).toString();
        g.basePrice = query.value(5).toDouble();
        g.coverImagePath = query.value(6).toString();
        g.isOwned = owned.contains(g.id);
        games.append(g);
    }
    return games;
}

QStringList StoreService::fetchGenres()
{
    QStringList genres{"All Genres"};
    QSqlQuery query("SELECT DISTINCT Genre FROM Games WHERE Genre IS NOT NULL AND Genre <> '' ORDER BY Genre");
    while (query.next())
        genres.append(query.value(0).toString());
    return genres;
}

bool StoreService::fetchGameDetails(int gameId, int userId, Game &gameOut)
{
    QSqlQuery query;
    query.prepare("SELECT GameID, Title, BasePrice, Description, CoverImagePath, Developer, Publisher, "
                  "Genre, ReleaseDate, Screenshot1Path, Screenshot2Path, Screenshot3Path, "
                  "Screenshot4Path, MinRequirements, RecRequirements "
                  "FROM Games WHERE GameID = :id");
    query.bindValue(":id", gameId);

    if (!query.exec() || !query.next())
        return false;

    gameOut.id = query.value(0).toInt();
    gameOut.title = query.value(1).toString();
    gameOut.basePrice = query.value(2).toDouble();
    gameOut.description = query.value(3).toString();
    gameOut.coverImagePath = query.value(4).toString();
    gameOut.developer = query.value(5).toString();
    gameOut.publisher = query.value(6).toString();
    gameOut.genre = query.value(7).toString();
    gameOut.releaseDate = query.value(8).toString();
    gameOut.screenshot1Path = query.value(9).toString();
    gameOut.screenshot2Path = query.value(10).toString();
    gameOut.screenshot3Path = query.value(11).toString();
    gameOut.screenshot4Path = query.value(12).toString();
    gameOut.minRequirements = query.value(13).toString();
    gameOut.recRequirements = query.value(14).toString();
    gameOut.isOwned = isGameOwned(userId, gameId);
    return true;
}

QList<Review> StoreService::fetchReviews(int gameId)
{
    QList<Review> list;
    QSqlQuery query;
    query.prepare("SELECT r.ReviewID, r.GameID, COALESCE(u.Username, 'Anonymous'), "
                  "r.IsRecommended, r.ReviewText, DATE_FORMAT(r.ReviewDate, '%Y-%m-%d') "
                  "FROM Reviews r LEFT JOIN Users u ON r.UserID = u.UserID "
                  "WHERE r.GameID = :gid ORDER BY r.ReviewDate DESC");
    query.bindValue(":gid", gameId);
    if (!query.exec())
        return list;

    while (query.next()) {
        Review rev;
        rev.reviewId = query.value(0).toInt();
        rev.gameId = query.value(1).toInt();
        rev.username = query.value(2).toString();
        rev.isRecommended = query.value(3).toBool();
        rev.reviewText = query.value(4).toString();
        rev.reviewDate = query.value(5).toString();
        list.append(rev);
    }
    return list;
}

bool StoreService::submitReview(int gameId, int userId, bool recommended, const QString &text, QString &errorOut)
{
    if (text.trimmed().isEmpty()) {
        errorOut = "Please write a brief review before submitting.";
        return false;
    }
    QSqlQuery query;
    query.prepare("INSERT INTO Reviews (GameID, UserID, IsRecommended, ReviewText) "
                  "VALUES (:gid, :uid, :rec, :txt)");
    query.bindValue(":gid", gameId);
    query.bindValue(":uid", userId);
    query.bindValue(":rec", recommended ? 1 : 0);
    query.bindValue(":txt", text.trimmed());
    if (!query.exec()) {
        errorOut = query.lastError().text();
        return false;
    }
    return true;
}

bool StoreService::isGameOwned(int userId, int gameId)
{
    if (userId <= 0 || gameId <= 0) return false;
    QSqlQuery q;
    q.prepare("SELECT 1 FROM User_Licenses WHERE UserID = :uid AND GameID = :gid");
    q.bindValue(":uid", userId);
    q.bindValue(":gid", gameId);
    return q.exec() && q.next();
}

bool StoreService::purchaseSingleGame(int userId, int gameId, QString &messageOut)
{
    if (userId <= 0 || gameId <= 0) {
        messageOut = "Invalid user or game session.";
        return false;
    }
    if (isGameOwned(userId, gameId)) {
        messageOut = "You already own this game in your library.";
        return false;
    }

    QSqlQuery pq;
    pq.prepare("SELECT Title, BasePrice FROM Games WHERE GameID = :gid");
    pq.bindValue(":gid", gameId);
    if (!pq.exec() || !pq.next()) {
        messageOut = "Could not retrieve game pricing.";
        return false;
    }
    const QString title = pq.value(0).toString();
    const double price = pq.value(1).toDouble();

    QSqlQuery wq;
    wq.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
    wq.bindValue(":uid", userId);
    double balance = 0.0;
    if (wq.exec() && wq.next())
        balance = wq.value(0).toDouble();

    if (balance < price) {
        messageOut = QString("Insufficient funds. You need $%1 but have $%2 in your wallet.")
                         .arg(price, 0, 'f', 2)
                         .arg(balance, 0, 'f', 2);
        return false;
    }

    QSqlDatabase db = DatabaseManager::instance().database();
    db.transaction();
    bool ok = true;

    QSqlQuery upd;
    upd.prepare("UPDATE Users SET WalletBalance = WalletBalance - :p WHERE UserID = :uid");
    upd.bindValue(":p", price);
    upd.bindValue(":uid", userId);
    if (!upd.exec()) ok = false;

    QSqlQuery trans;
    trans.prepare("INSERT INTO Transactions (UserID, TotalAmount, PaymentMethod) VALUES (:uid, :amt, 'Wallet')");
    trans.bindValue(":uid", userId);
    trans.bindValue(":amt", price);
    if (!trans.exec()) ok = false;

    QSqlQuery lic;
    lic.prepare("INSERT INTO User_Licenses (UserID, GameID, PurchaseDate) VALUES (:uid, :gid, CURDATE())");
    lic.bindValue(":uid", userId);
    lic.bindValue(":gid", gameId);
    if (!lic.exec()) ok = false;

    // Remove from cart if it happened to be there
    QSqlQuery cleanCart;
    cleanCart.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid AND GameID = :gid");
    cleanCart.bindValue(":uid", userId);
    cleanCart.bindValue(":gid", gameId);
    cleanCart.exec();

    if (ok) {
        db.commit();
        messageOut = QString("Successfully purchased \"%1\" for $%2!").arg(title).arg(price, 0, 'f', 2);
        return true;
    }

    db.rollback();
    messageOut = "Transaction failed. No funds were deducted.";
    return false;
}

bool StoreService::addToCart(int userId, int gameId, QString &messageOut)
{
    if (userId <= 0 || gameId <= 0) {
        messageOut = "Session error. Please log in again.";
        return false;
    }
    if (isGameOwned(userId, gameId)) {
        messageOut = "You already own this game! Check your Library.";
        return false;
    }

    QSqlQuery checkCart;
    checkCart.prepare("SELECT 1 FROM Shopping_Cart WHERE UserID = :uid AND GameID = :gid");
    checkCart.bindValue(":uid", userId);
    checkCart.bindValue(":gid", gameId);
    if (checkCart.exec() && checkCart.next()) {
        messageOut = "This game is already in your shopping cart.";
        return false;
    }

    QSqlQuery insert;
    insert.prepare("INSERT INTO Shopping_Cart (UserID, GameID) VALUES (:uid, :gid)");
    insert.bindValue(":uid", userId);
    insert.bindValue(":gid", gameId);
    if (insert.exec()) {
        messageOut = "Game added to your shopping cart!";
        return true;
    }

    messageOut = "Could not add game to cart: " + insert.lastError().text();
    return false;
}

QList<CartItem> StoreService::fetchCart(int userId, double &totalOut)
{
    QList<CartItem> items;
    totalOut = 0.0;

    QSqlQuery q;
    q.prepare("SELECT g.GameID, g.Title, COALESCE(g.Genre, ''), g.BasePrice "
              "FROM Games g JOIN Shopping_Cart c ON g.GameID = c.GameID "
              "WHERE c.UserID = :uid ORDER BY c.AddedDate DESC");
    q.bindValue(":uid", userId);
    if (!q.exec())
        return items;

    while (q.next()) {
        CartItem item;
        item.gameId = q.value(0).toInt();
        item.title = q.value(1).toString();
        item.genre = q.value(2).toString();
        item.price = q.value(3).toDouble();
        totalOut += item.price;
        items.append(item);
    }
    return items;
}

int StoreService::getCartCount(int userId)
{
    if (userId <= 0) return 0;
    QSqlQuery q;
    q.prepare("SELECT COUNT(*) FROM Shopping_Cart WHERE UserID = :uid");
    q.bindValue(":uid", userId);
    if (q.exec() && q.next())
        return q.value(0).toInt();
    return 0;
}

bool StoreService::removeFromCart(int userId, int gameId)
{
    QSqlQuery q;
    q.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid AND GameID = :gid");
    q.bindValue(":uid", userId);
    q.bindValue(":gid", gameId);
    return q.exec();
}

bool StoreService::clearCart(int userId)
{
    QSqlQuery q;
    q.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid");
    q.bindValue(":uid", userId);
    return q.exec();
}

bool StoreService::checkoutCart(int userId, QString &messageOut)
{
    // Clean any already-owned games first
    QSqlQuery clean;
    clean.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid AND GameID IN "
                  "(SELECT GameID FROM User_Licenses WHERE UserID = :uid)");
    clean.bindValue(":uid", userId);
    clean.exec();

    QSqlQuery totalQuery;
    totalQuery.prepare("SELECT COUNT(*), COALESCE(SUM(g.BasePrice), 0) "
                       "FROM Games g JOIN Shopping_Cart c ON g.GameID = c.GameID "
                       "WHERE c.UserID = :uid");
    totalQuery.bindValue(":uid", userId);

    int itemCount = 0;
    double total = 0.0;
    if (totalQuery.exec() && totalQuery.next()) {
        itemCount = totalQuery.value(0).toInt();
        total = totalQuery.value(1).toDouble();
    }

    if (itemCount == 0) {
        messageOut = "Your cart is empty or you already own these games.";
        return false;
    }

    QSqlQuery balQuery;
    balQuery.prepare("SELECT WalletBalance FROM Users WHERE UserID = :uid");
    balQuery.bindValue(":uid", userId);
    double balance = 0.0;
    if (balQuery.exec() && balQuery.next())
        balance = balQuery.value(0).toDouble();

    if (balance < total) {
        messageOut = QString("Insufficient balance! You need $%1 but only have $%2.")
                         .arg(total, 0, 'f', 2)
                         .arg(balance, 0, 'f', 2);
        return false;
    }

    QSqlDatabase db = DatabaseManager::instance().database();
    db.transaction();
    bool ok = true;

    QSqlQuery upd;
    upd.prepare("UPDATE Users SET WalletBalance = WalletBalance - :t WHERE UserID = :uid");
    upd.bindValue(":t", total);
    upd.bindValue(":uid", userId);
    if (!upd.exec()) ok = false;

    QSqlQuery trans;
    trans.prepare("INSERT INTO Transactions (UserID, TotalAmount, PaymentMethod) VALUES (:uid, :amt, 'Wallet')");
    trans.bindValue(":uid", userId);
    trans.bindValue(":amt", total);
    if (!trans.exec()) ok = false;

    QSqlQuery lic;
    lic.prepare("INSERT IGNORE INTO User_Licenses (UserID, GameID, PurchaseDate) "
                "SELECT UserID, GameID, CURDATE() FROM Shopping_Cart WHERE UserID = :uid");
    lic.bindValue(":uid", userId);
    if (!lic.exec()) ok = false;

    QSqlQuery del;
    del.prepare("DELETE FROM Shopping_Cart WHERE UserID = :uid");
    del.bindValue(":uid", userId);
    if (!del.exec()) ok = false;

    if (ok) {
        db.commit();
        messageOut = QString("Purchase complete! %1 game(s) added to your Library.").arg(itemCount);
        return true;
    }

    db.rollback();
    messageOut = "Database transaction failed. No money was deducted.";
    return false;
}

QList<LibraryItem> StoreService::fetchLibrary(int userId)
{
    QList<LibraryItem> items;
    QSqlQuery q;
    q.prepare("SELECT g.GameID, g.Title, COALESCE(g.Genre, ''), g.CoverImagePath, "
              "DATE_FORMAT(l.PurchaseDate, '%Y-%m-%d') "
              "FROM Games g JOIN User_Licenses l ON g.GameID = l.GameID "
              "WHERE l.UserID = :uid ORDER BY l.PurchaseDate DESC, g.Title ASC");
    q.bindValue(":uid", userId);
    if (!q.exec())
        return items;

    while (q.next()) {
        LibraryItem item;
        item.gameId = q.value(0).toInt();
        item.title = q.value(1).toString();
        item.genre = q.value(2).toString();
        item.coverImagePath = q.value(3).toString();
        item.purchaseDate = q.value(4).toString();
        items.append(item);
    }
    return items;
}
