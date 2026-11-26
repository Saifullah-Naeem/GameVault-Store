#include "DatabaseManager.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QSqlError>

namespace {

QString resolveSetting(const char *envKey, const QSettings *ini, const QString &iniKey,
                       const QString &fallback)
{
    const QString envVal = qEnvironmentVariable(envKey);
    if (!envVal.isEmpty())
        return envVal;
    if (ini && ini->contains(iniKey))
        return ini->value(iniKey).toString();
    return fallback;
}

QString findConfigIni()
{
    const QStringList candidates = {
        QDir::currentPath() + "/config.ini",
        QCoreApplication::applicationDirPath() + "/config.ini",
        QCoreApplication::applicationDirPath() + "/../config.ini"
    };
    for (const QString &path : candidates) {
        if (QFileInfo::exists(path))
            return path;
    }
    return {};
}

} // namespace

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager inst;
    return inst;
}

DatabaseManager::~DatabaseManager()
{
    disconnect();
}

bool DatabaseManager::connect(QString *errorOut)
{
    if (m_db.isValid() && m_db.isOpen())
        return true;

    const QString iniPath = findConfigIni();
    std::unique_ptr<QSettings> ini;
    if (!iniPath.isEmpty())
        ini = std::make_unique<QSettings>(iniPath, QSettings::IniFormat);

    const QString host = resolveSetting("GAMEVAULT_DB_HOST", ini.get(), "database/host", "127.0.0.1");
    const int port = resolveSetting("GAMEVAULT_DB_PORT", ini.get(), "database/port", "3306").toInt();
    const QString dbName = resolveSetting("GAMEVAULT_DB_NAME", ini.get(), "database/name", "PureGameStorefrontDB");
    const QString user = resolveSetting("GAMEVAULT_DB_USER", ini.get(), "database/user", "root");
    const QString pass = resolveSetting("GAMEVAULT_DB_PASS", ini.get(), "database/password", "");

    if (!QSqlDatabase::contains(QSqlDatabase::defaultConnection))
        m_db = QSqlDatabase::addDatabase("QMYSQL");
    else
        m_db = QSqlDatabase::database(QSqlDatabase::defaultConnection);

    m_db.setHostName(host);
    m_db.setPort(port > 0 ? port : 3306);
    m_db.setDatabaseName(dbName);
    m_db.setUserName(user);
    m_db.setPassword(pass);

    if (!m_db.open()) {
        m_lastError = m_db.lastError().text();
        if (errorOut) *errorOut = m_lastError;
        qCritical() << "Database connection failed:" << m_lastError;
        return false;
    }

    m_lastError.clear();
    qInfo() << "Connected to MySQL database" << dbName << "on" << host;
    return true;
}

void DatabaseManager::disconnect()
{
    if (m_db.isValid() && m_db.isOpen())
        m_db.close();
}

bool DatabaseManager::isConnected() const
{
    return m_db.isValid() && m_db.isOpen();
}

QSqlDatabase DatabaseManager::database() const
{
    return m_db;
}

QString DatabaseManager::lastError() const
{
    return m_lastError;
}
