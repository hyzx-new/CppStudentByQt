#pragma once

#include <QString>

struct DbConfig
{
    QString host = QStringLiteral("127.0.0.1");
    int port = 3306;
    QString databaseName = QStringLiteral("student_manager");
    QString userName = QStringLiteral("student_app");
    QString password = QStringLiteral("Student@123456");
};
