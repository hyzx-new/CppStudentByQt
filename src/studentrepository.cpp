#include "studentrepository.h"

#include <QSqlDatabase>
#include <QSqlError>

#include <utility>

StudentRepository::StudentRepository(QString connectionName)
    : m_connectionName(std::move(connectionName))
{
}

bool StudentRepository::create(const Student &student, QString *errorMessage) const
{
    QSqlQuery query(database());
    query.prepare(QStringLiteral(R"(
        INSERT INTO students
            (student_no, name, gender, age, major, phone, email, address)
        VALUES
            (?, ?, ?, ?, ?, ?, ?, ?)
    )"));
    query.addBindValue(student.studentNo);
    query.addBindValue(student.name);
    query.addBindValue(student.gender);
    query.addBindValue(student.age);
    query.addBindValue(student.major);
    query.addBindValue(student.phone);
    query.addBindValue(student.email);
    query.addBindValue(student.address);

    if (!query.exec()) {
        setError(query, errorMessage);
        return false;
    }

    return true;
}

bool StudentRepository::update(const Student &student, QString *errorMessage) const
{
    QSqlQuery query(database());
    query.prepare(QStringLiteral(R"(
        UPDATE students
        SET student_no = ?,
            name = ?,
            gender = ?,
            age = ?,
            major = ?,
            phone = ?,
            email = ?,
            address = ?
        WHERE id = ?
    )"));
    query.addBindValue(student.studentNo);
    query.addBindValue(student.name);
    query.addBindValue(student.gender);
    query.addBindValue(student.age);
    query.addBindValue(student.major);
    query.addBindValue(student.phone);
    query.addBindValue(student.email);
    query.addBindValue(student.address);
    query.addBindValue(student.id);

    if (!query.exec()) {
        setError(query, errorMessage);
        return false;
    }

    return true;
}

bool StudentRepository::remove(qlonglong id, QString *errorMessage) const
{
    QSqlQuery query(database());
    query.prepare(QStringLiteral("DELETE FROM students WHERE id = ?"));
    query.addBindValue(id);

    if (!query.exec()) {
        setError(query, errorMessage);
        return false;
    }

    return true;
}

bool StudentRepository::getById(qlonglong id, Student *student, QString *errorMessage) const
{
    QSqlQuery query(database());
    query.prepare(QStringLiteral(R"(
        SELECT id, student_no, name, gender, age, major, phone, email, address
        FROM students
        WHERE id = ?
    )"));
    query.addBindValue(id);

    if (!query.exec()) {
        setError(query, errorMessage);
        return false;
    }

    if (!query.next()) {
        if (errorMessage) {
            *errorMessage = QStringLiteral("没有找到 id=%1 的学生记录。").arg(id);
        }
        return false;
    }

    if (student) {
        student->id = query.value(0).toLongLong();
        student->studentNo = query.value(1).toString();
        student->name = query.value(2).toString();
        student->gender = query.value(3).toString();
        student->age = query.value(4).toInt();
        student->major = query.value(5).toString();
        student->phone = query.value(6).toString();
        student->email = query.value(7).toString();
        student->address = query.value(8).toString();
    }

    return true;
}

QSqlQuery StudentRepository::listQuery(const QString &keyword, QString *errorMessage) const
{
    QSqlQuery query(database());
    const QString baseSql = QStringLiteral(R"(
        SELECT
            id,
            student_no AS '学号',
            name AS '姓名',
            gender AS '性别',
            age AS '年龄',
            major AS '专业',
            phone AS '电话',
            email AS '邮箱',
            address AS '地址',
            DATE_FORMAT(created_at, '%Y-%m-%d %H:%i') AS '创建时间'
        FROM students
    )");

    const QString trimmedKeyword = keyword.trimmed();
    if (trimmedKeyword.isEmpty()) {
        query.prepare(baseSql + QStringLiteral(" ORDER BY id DESC"));
    } else {
        query.prepare(baseSql + QStringLiteral(R"(
            WHERE student_no LIKE ?
               OR name LIKE ?
               OR major LIKE ?
               OR phone LIKE ?
            ORDER BY id DESC
        )"));
        const QString pattern = QStringLiteral("%") + trimmedKeyword + QStringLiteral("%");
        query.addBindValue(pattern);
        query.addBindValue(pattern);
        query.addBindValue(pattern);
        query.addBindValue(pattern);
    }

    if (!query.exec()) {
        setError(query, errorMessage);
    }

    return query;
}

QSqlDatabase StudentRepository::database() const
{
    return QSqlDatabase::database(m_connectionName);
}

void StudentRepository::setError(const QSqlQuery &query, QString *errorMessage)
{
    if (errorMessage) {
        *errorMessage = query.lastError().text();
    }
}
