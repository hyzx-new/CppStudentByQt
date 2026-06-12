#include "databasemanager.h"

#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

#include <utility>

DatabaseManager::DatabaseManager(QString connectionName)
    : m_connectionName(std::move(connectionName))
{
}

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::open(const DbConfig &config, QString *errorMessage)
{
    if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QMYSQL"))) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("当前 Qt 环境没有加载到 QMYSQL 驱动。\n可用驱动：%1")
                                .arg(QSqlDatabase::drivers().join(QStringLiteral(", ")));
        }
        return false;
    }

    if (m_isOpen) {
        close();
    }

    QSqlDatabase db;
    if (QSqlDatabase::contains(m_connectionName)) {
        db = QSqlDatabase::database(m_connectionName, false);
    } else {
        db = QSqlDatabase::addDatabase(QStringLiteral("QMYSQL"), m_connectionName);
    }

    db.setHostName(config.host);
    db.setPort(config.port);
    db.setDatabaseName(config.databaseName);
    db.setUserName(config.userName);
    db.setPassword(config.password);

    if (!db.open()) {
        if (errorMessage) {
            *errorMessage = db.lastError().text();
        }
        return false;
    }

    m_isOpen = true;
    if (!ensureSchema(errorMessage)) {
        close();
        return false;
    }

    return true;
}

void DatabaseManager::close()
{
    if (!QSqlDatabase::contains(m_connectionName)) {
        m_isOpen = false;
        return;
    }

    QSqlDatabase db = QSqlDatabase::database(m_connectionName, false);
    if (db.isValid() && db.isOpen()) {
        db.close();
    }
    m_isOpen = false;
}

bool DatabaseManager::isOpen() const
{
    return m_isOpen;
}

QString DatabaseManager::connectionName() const
{
    return m_connectionName;
}

bool DatabaseManager::ensureSchema(QString *errorMessage) const
{
    QSqlDatabase db = QSqlDatabase::database(m_connectionName);
    QSqlQuery query(db);
    const QString sql = QStringLiteral(R"(
        CREATE TABLE IF NOT EXISTS students (
            id BIGINT UNSIGNED NOT NULL AUTO_INCREMENT,
            student_no VARCHAR(32) NOT NULL,
            name VARCHAR(64) NOT NULL,
            gender VARCHAR(16) NOT NULL,
            age INT NOT NULL,
            major VARCHAR(128) NULL,
            phone VARCHAR(32) NULL,
            email VARCHAR(128) NULL,
            address VARCHAR(255) NULL,
            created_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP,
            updated_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
            PRIMARY KEY (id),
            UNIQUE KEY uk_students_student_no (student_no),
            KEY idx_students_name (name),
            KEY idx_students_major (major)
        ) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci
    )");

    if (!query.exec(sql)) {
        if (errorMessage) {
            *errorMessage = query.lastError().text();
        }
        return false;
    }

    return true;
}
