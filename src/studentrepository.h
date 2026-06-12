#pragma once

#include "student.h"

#include <QSqlQuery>
#include <QString>

class QSqlDatabase;

class StudentRepository
{
public:
    explicit StudentRepository(QString connectionName);

    bool create(const Student &student, QString *errorMessage) const;
    bool update(const Student &student, QString *errorMessage) const;
    bool remove(qlonglong id, QString *errorMessage) const;
    bool getById(qlonglong id, Student *student, QString *errorMessage) const;
    QSqlQuery listQuery(const QString &keyword, QString *errorMessage) const;

private:
    QSqlDatabase database() const;
    static void setError(const QSqlQuery &query, QString *errorMessage);

    QString m_connectionName;
};
