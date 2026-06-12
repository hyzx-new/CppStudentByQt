#include "mainwindow.h"

#include "dbconfig.h"
#include "studentdialog.h"

#include <QApplication>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QSpinBox>
#include <QStatusBar>
#include <QStyle>
#include <QTableView>
#include <QToolBar>
#include <QVBoxLayout>

#include <utility>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    buildUi();
    setDatabaseControlsEnabled(false);
    resize(1180, 720);
}

void MainWindow::connectToDatabase()
{
    DbConfig config;
    config.host = m_hostEdit->text().trimmed();
    config.port = m_portSpin->value();
    config.databaseName = m_databaseEdit->text().trimmed();
    config.userName = m_userEdit->text().trimmed();
    config.password = m_passwordEdit->text();

    QString errorMessage;
    if (!m_database.open(config, &errorMessage)) {
        showError(QStringLiteral("连接失败"), errorMessage);
        return;
    }

    m_repository = std::make_unique<StudentRepository>(m_database.connectionName());
    setDatabaseControlsEnabled(true);
    refreshStudents();
    statusBar()->showMessage(QStringLiteral("数据库连接成功：%1@%2:%3/%4")
                                 .arg(config.userName, config.host)
                                 .arg(config.port)
                                 .arg(config.databaseName));
}

void MainWindow::refreshStudents()
{
    if (!m_repository) {
        return;
    }

    QString errorMessage;
    QSqlQuery query = m_repository->listQuery(m_searchEdit->text(), &errorMessage);
    if (!errorMessage.isEmpty()) {
        showError(QStringLiteral("查询失败"), errorMessage);
        return;
    }

    m_model->setQuery(std::move(query));
    if (m_model->lastError().isValid()) {
        showError(QStringLiteral("查询失败"), m_model->lastError().text());
        return;
    }

    m_tableView->hideColumn(0);
    m_tableView->resizeColumnsToContents();
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    updateActions();
}

void MainWindow::addStudent()
{
    if (!m_repository) {
        return;
    }

    StudentDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("新增学生"));

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    QString errorMessage;
    if (!m_repository->create(dialog.student(), &errorMessage)) {
        showError(QStringLiteral("新增失败"), errorMessage);
        return;
    }

    refreshStudents();
    statusBar()->showMessage(QStringLiteral("新增学生成功"), 3000);
}

void MainWindow::editSelectedStudent()
{
    if (!m_repository) {
        return;
    }

    const qlonglong id = selectedStudentId();
    if (id <= 0) {
        return;
    }

    Student student;
    QString errorMessage;
    if (!m_repository->getById(id, &student, &errorMessage)) {
        showError(QStringLiteral("读取失败"), errorMessage);
        return;
    }

    StudentDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("编辑学生"));
    dialog.setStudent(student);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Student updatedStudent = dialog.student();
    updatedStudent.id = id;

    if (!m_repository->update(updatedStudent, &errorMessage)) {
        showError(QStringLiteral("保存失败"), errorMessage);
        return;
    }

    refreshStudents();
    statusBar()->showMessage(QStringLiteral("保存学生成功"), 3000);
}

void MainWindow::deleteSelectedStudent()
{
    if (!m_repository) {
        return;
    }

    const qlonglong id = selectedStudentId();
    if (id <= 0) {
        return;
    }

    const int result = QMessageBox::question(
        this,
        QStringLiteral("确认删除"),
        QStringLiteral("确定要删除选中的学生记录吗？此操作不能撤销。"));
    if (result != QMessageBox::Yes) {
        return;
    }

    QString errorMessage;
    if (!m_repository->remove(id, &errorMessage)) {
        showError(QStringLiteral("删除失败"), errorMessage);
        return;
    }

    refreshStudents();
    statusBar()->showMessage(QStringLiteral("删除学生成功"), 3000);
}

void MainWindow::updateActions()
{
    const bool connected = static_cast<bool>(m_repository);
    const bool hasSelection = selectedStudentId() > 0;

    m_searchEdit->setEnabled(connected);
    m_searchButton->setEnabled(connected);
    m_refreshButton->setEnabled(connected);
    m_addButton->setEnabled(connected);
    m_editButton->setEnabled(connected && hasSelection);
    m_deleteButton->setEnabled(connected && hasSelection);
}

void MainWindow::buildUi()
{
    auto *centralWidget = new QWidget(this);
    auto *rootLayout = new QVBoxLayout(centralWidget);

    auto *connectionGroup = new QGroupBox(QStringLiteral("数据库连接"), centralWidget);
    auto *connectionLayout = new QGridLayout(connectionGroup);

    m_hostEdit = new QLineEdit(QStringLiteral("127.0.0.1"), connectionGroup);
    m_portSpin = new QSpinBox(connectionGroup);
    m_portSpin->setRange(1, 65535);
    m_portSpin->setValue(3306);
    m_databaseEdit = new QLineEdit(QStringLiteral("student_manager"), connectionGroup);
    m_userEdit = new QLineEdit(QStringLiteral("student_app"), connectionGroup);
    m_passwordEdit = new QLineEdit(QStringLiteral("Student@123456"), connectionGroup);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_connectButton = new QPushButton(style()->standardIcon(QStyle::SP_DialogApplyButton), QStringLiteral("连接"), connectionGroup);

    connectionLayout->addWidget(new QLabel(QStringLiteral("主机"), connectionGroup), 0, 0);
    connectionLayout->addWidget(m_hostEdit, 0, 1);
    connectionLayout->addWidget(new QLabel(QStringLiteral("端口"), connectionGroup), 0, 2);
    connectionLayout->addWidget(m_portSpin, 0, 3);
    connectionLayout->addWidget(new QLabel(QStringLiteral("数据库"), connectionGroup), 0, 4);
    connectionLayout->addWidget(m_databaseEdit, 0, 5);
    connectionLayout->addWidget(new QLabel(QStringLiteral("用户"), connectionGroup), 1, 0);
    connectionLayout->addWidget(m_userEdit, 1, 1);
    connectionLayout->addWidget(new QLabel(QStringLiteral("密码"), connectionGroup), 1, 2);
    connectionLayout->addWidget(m_passwordEdit, 1, 3);
    connectionLayout->addWidget(m_connectButton, 1, 5);

    auto *toolbarWidget = new QWidget(centralWidget);
    auto *toolbarLayout = new QHBoxLayout(toolbarWidget);
    toolbarLayout->setContentsMargins(0, 0, 0, 0);

    m_searchEdit = new QLineEdit(toolbarWidget);
    m_searchEdit->setPlaceholderText(QStringLiteral("按学号、姓名、专业、电话搜索"));
    m_searchButton = new QPushButton(style()->standardIcon(QStyle::SP_FileDialogContentsView), QStringLiteral("搜索"), toolbarWidget);
    m_refreshButton = new QPushButton(style()->standardIcon(QStyle::SP_BrowserReload), QStringLiteral("刷新"), toolbarWidget);
    m_addButton = new QPushButton(style()->standardIcon(QStyle::SP_FileDialogNewFolder), QStringLiteral("新增"), toolbarWidget);
    m_editButton = new QPushButton(style()->standardIcon(QStyle::SP_FileDialogDetailedView), QStringLiteral("编辑"), toolbarWidget);
    m_deleteButton = new QPushButton(style()->standardIcon(QStyle::SP_TrashIcon), QStringLiteral("删除"), toolbarWidget);

    toolbarLayout->addWidget(m_searchEdit, 1);
    toolbarLayout->addWidget(m_searchButton);
    toolbarLayout->addWidget(m_refreshButton);
    toolbarLayout->addSpacing(12);
    toolbarLayout->addWidget(m_addButton);
    toolbarLayout->addWidget(m_editButton);
    toolbarLayout->addWidget(m_deleteButton);

    m_model = new QSqlQueryModel(this);
    m_tableView = new QTableView(centralWidget);
    m_tableView->setModel(m_model);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tableView->verticalHeader()->setVisible(false);

    rootLayout->addWidget(connectionGroup);
    rootLayout->addWidget(toolbarWidget);
    rootLayout->addWidget(m_tableView, 1);

    setCentralWidget(centralWidget);
    setWindowTitle(QStringLiteral("学生信息管理系统"));
    statusBar()->showMessage(QStringLiteral("请先连接 MySQL 数据库"));

    connect(m_connectButton, &QPushButton::clicked, this, &MainWindow::connectToDatabase);
    connect(m_searchButton, &QPushButton::clicked, this, &MainWindow::refreshStudents);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &MainWindow::refreshStudents);
    connect(m_refreshButton, &QPushButton::clicked, this, &MainWindow::refreshStudents);
    connect(m_addButton, &QPushButton::clicked, this, &MainWindow::addStudent);
    connect(m_editButton, &QPushButton::clicked, this, &MainWindow::editSelectedStudent);
    connect(m_deleteButton, &QPushButton::clicked, this, &MainWindow::deleteSelectedStudent);
    connect(m_tableView->selectionModel(), &QItemSelectionModel::selectionChanged, this, &MainWindow::updateActions);
    connect(m_tableView, &QTableView::doubleClicked, this, &MainWindow::editSelectedStudent);
}

void MainWindow::setDatabaseControlsEnabled(bool enabled)
{
    m_searchEdit->setEnabled(enabled);
    m_searchButton->setEnabled(enabled);
    m_refreshButton->setEnabled(enabled);
    m_addButton->setEnabled(enabled);
    m_editButton->setEnabled(false);
    m_deleteButton->setEnabled(false);
}

qlonglong MainWindow::selectedStudentId() const
{
    if (!m_tableView || !m_tableView->selectionModel()) {
        return 0;
    }

    const QModelIndexList rows = m_tableView->selectionModel()->selectedRows(0);
    if (rows.isEmpty()) {
        return 0;
    }

    return m_model->data(rows.first(), Qt::DisplayRole).toLongLong();
}

void MainWindow::showError(const QString &title, const QString &message)
{
    QMessageBox::critical(this, title, message.isEmpty() ? QStringLiteral("未知错误") : message);
}
