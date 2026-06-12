#pragma once

#include "databasemanager.h"
#include "studentrepository.h"

#include <QMainWindow>

#include <memory>

class QLineEdit;
class QPushButton;
class QSqlQueryModel;
class QSpinBox;
class QTableView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void connectToDatabase();
    void refreshStudents();
    void addStudent();
    void editSelectedStudent();
    void deleteSelectedStudent();
    void updateActions();

private:
    void buildUi();
    void setDatabaseControlsEnabled(bool enabled);
    qlonglong selectedStudentId() const;
    void showError(const QString &title, const QString &message);

    DatabaseManager m_database;
    std::unique_ptr<StudentRepository> m_repository;

    QLineEdit *m_hostEdit = nullptr;
    QSpinBox *m_portSpin = nullptr;
    QLineEdit *m_databaseEdit = nullptr;
    QLineEdit *m_userEdit = nullptr;
    QLineEdit *m_passwordEdit = nullptr;
    QPushButton *m_connectButton = nullptr;

    QLineEdit *m_searchEdit = nullptr;
    QPushButton *m_searchButton = nullptr;
    QPushButton *m_refreshButton = nullptr;
    QPushButton *m_addButton = nullptr;
    QPushButton *m_editButton = nullptr;
    QPushButton *m_deleteButton = nullptr;

    QTableView *m_tableView = nullptr;
    QSqlQueryModel *m_model = nullptr;
};
