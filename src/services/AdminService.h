#pragma once

#include "models/Game.h"
#include <QList>
#include <QString>

/**
 * @brief Handles Admin catalog CRUD operations on the `Games` table.
 */
class AdminService
{
public:
    QList<Game> fetchAllGames();
    bool addGame(const Game &game, QString &errorOut);
    bool updateGame(const Game &game, QString &errorOut);
    bool deleteGame(int gameId, QString &errorOut);
};
