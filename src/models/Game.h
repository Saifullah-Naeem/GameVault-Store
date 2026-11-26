#pragma once

#include <QString>

/**
 * @brief Represents a game catalog entry from the `Games` table.
 */
struct Game {
    int id = -1;
    QString title;
    QString developer;
    QString publisher;
    QString genre;
    double basePrice = 0.0;
    QString releaseDate;
    QString description;
    QString coverImagePath;
    QString screenshot1Path;
    QString screenshot2Path;
    QString screenshot3Path;
    QString screenshot4Path;
    QString minRequirements;
    QString recRequirements;
    bool isOwned = false;
};
