#pragma once

#include "dbconfig.h"

#include <QString>

class DatabaseManager
{
public:
    explicit DatabaseManager(QString connectionName = QStringLiteral("student_manager_connection"));
    ~DatabaseManager();

    bool open(const DbConfig &config, QString *errorMessage);
    void close();

    bool isOpen() const;
    QString connectionName() const;

private:
    bool ensureSchema(QString *errorMessage) const;

    QString m_connectionName;
    bool m_isOpen = false;
};
