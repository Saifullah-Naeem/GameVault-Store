#pragma once

#include <QSqlDatabase>
#include <QString>

/**
 * @brief Manages the application's MySQL connection lifecycle.
 *
 * Reads connection settings from (in priority order):
 *   1. Environment variables: GAMEVAULT_DB_HOST, GAMEVAULT_DB_PORT,
 *      GAMEVAULT_DB_NAME, GAMEVAULT_DB_USER, GAMEVAULT_DB_PASS
 *   2. Optional local `config.ini` file beside the executable or working dir
 *   3. Sensible localhost defaults
 */
class DatabaseManager
{
public:
    static DatabaseManager& instance();

    bool connect(QString *errorOut = nullptr);
    void disconnect();
    bool isConnected() const;
    QSqlDatabase database() const;
    QString lastError() const;

private:
    DatabaseManager() = default;
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    QSqlDatabase m_db;
    QString m_lastError;
};
