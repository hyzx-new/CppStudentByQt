#pragma once

#include <QString>

struct Student
{
    qlonglong id = 0;
    QString studentNo;
    QString name;
    QString gender = QStringLiteral("男");
    int age = 18;
    QString major;
    QString phone;
    QString email;
    QString address;
};
