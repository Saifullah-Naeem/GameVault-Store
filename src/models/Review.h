#pragma once

#include <QString>

/**
 * @brief Represents a user review from the `Reviews` table and a cart item.
 */
struct Review {
    int reviewId = -1;
    int gameId = -1;
    QString username;
    bool isRecommended = true;
    QString reviewText;
    QString reviewDate;
};

struct CartItem {
    int gameId = -1;
    QString title;
    QString genre;
    double price = 0.0;
};

struct LibraryItem {
    int gameId = -1;
    QString title;
    QString genre;
    QString coverImagePath;
    QString purchaseDate;
};
