#pragma once

#include "models/Game.h"
#include "models/Review.h"
#include <QList>
#include <QStringList>

/**
 * @brief Handles storefront browsing, game details, cart, purchases, library, and reviews.
 */
class StoreService
{
public:
    QList<Game> fetchGames(int userId, const QString &searchTerm = QString(),
                           const QString &genreFilter = QString());
    QStringList fetchGenres();
    bool fetchGameDetails(int gameId, int userId, Game &gameOut);

    // Reviews
    QList<Review> fetchReviews(int gameId);
    bool submitReview(int gameId, int userId, bool recommended, const QString &text, QString &errorOut);

    // Direct Purchase & Cart
    bool isGameOwned(int userId, int gameId);
    bool purchaseSingleGame(int userId, int gameId, QString &messageOut);
    bool addToCart(int userId, int gameId, QString &messageOut);

    // User Hub (Cart + Library)
    QList<CartItem> fetchCart(int userId, double &totalOut);
    int getCartCount(int userId);
    bool removeFromCart(int userId, int gameId);
    bool clearCart(int userId);
    bool checkoutCart(int userId, QString &messageOut);
    QList<LibraryItem> fetchLibrary(int userId);
};
