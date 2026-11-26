#include "AdminService.h"

#include <QSqlError>
#include <QSqlQuery>

QList<Game> AdminService::fetchAllGames()
{
    QList<Game> games;
    QSqlQuery q("SELECT GameID, Title, COALESCE(Developer,''), COALESCE(Publisher,''), "
                "COALESCE(Genre,''), BasePrice, COALESCE(DATE_FORMAT(ReleaseDate,'%Y-%m-%d'),''), "
                "COALESCE(Description,'') "
                "FROM Games ORDER BY GameID ASC");
    while (q.next()) {
        Game g;
        g.id = q.value(0).toInt();
        g.title = q.value(1).toString();
        g.developer = q.value(2).toString();
        g.publisher = q.value(3).toString();
        g.genre = q.value(4).toString();
        g.basePrice = q.value(5).toDouble();
        g.releaseDate = q.value(6).toString();
        g.description = q.value(7).toString();
        games.append(g);
    }
    return games;
}

bool AdminService::addGame(const Game &game, QString &errorOut)
{
    if (game.title.trimmed().isEmpty()) {
        errorOut = "Game title cannot be empty.";
        return false;
    }

    QSqlQuery q;
    q.prepare("INSERT INTO Games (Title, Developer, Publisher, Genre, BasePrice, ReleaseDate, Description) "
              "VALUES (:t, :dev, :pub, :gen, :p, NULLIF(:rel, ''), :desc)");
    q.bindValue(":t", game.title.trimmed());
    q.bindValue(":dev", game.developer.trimmed());
    q.bindValue(":pub", game.publisher.trimmed());
    q.bindValue(":gen", game.genre.trimmed());
    q.bindValue(":p", game.basePrice);
    q.bindValue(":rel", game.releaseDate.trimmed());
    q.bindValue(":desc", game.description.trimmed());

    if (!q.exec()) {
        errorOut = q.lastError().text();
        return false;
    }
    return true;
}

bool AdminService::updateGame(const Game &game, QString &errorOut)
{
    QSqlQuery q;
    q.prepare("UPDATE Games SET Title = :t, Developer = :dev, Publisher = :pub, "
              "Genre = :gen, BasePrice = :p, Description = :desc WHERE GameID = :id");
    q.bindValue(":t", game.title.trimmed());
    q.bindValue(":dev", game.developer.trimmed());
    q.bindValue(":pub", game.publisher.trimmed());
    q.bindValue(":gen", game.genre.trimmed());
    q.bindValue(":p", game.basePrice);
    q.bindValue(":desc", game.description.trimmed());
    q.bindValue(":id", game.id);

    if (!q.exec()) {
        errorOut = q.lastError().text();
        return false;
    }
    return true;
}

bool AdminService::deleteGame(int gameId, QString &errorOut)
{
    QSqlQuery q;
    q.prepare("DELETE FROM Games WHERE GameID = :id");
    q.bindValue(":id", gameId);
    if (!q.exec()) {
        errorOut = "Could not delete game. It may be linked to existing user licenses or reviews.";
        return false;
    }
    return true;
}
