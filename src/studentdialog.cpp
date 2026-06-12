#include "studentdialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QSpinBox>
#include <QVBoxLayout>

StudentDialog::StudentDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("学生信息"));
    setModal(true);

    m_studentNoEdit = new QLineEdit(this);
    m_studentNoEdit->setPlaceholderText(QStringLiteral("例如：20260001"));

    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setPlaceholderText(QStringLiteral("请输入姓名"));

    m_genderCombo = new QComboBox(this);
    m_genderCombo->addItems({QStringLiteral("男"), QStringLiteral("女"), QStringLiteral("其他")});

    m_ageSpin = new QSpinBox(this);
    m_ageSpin->setRange(1, 120);
    m_ageSpin->setValue(18);

    m_majorEdit = new QLineEdit(this);
    m_phoneEdit = new QLineEdit(this);
    m_emailEdit = new QLineEdit(this);
    m_addressEdit = new QLineEdit(this);

    auto *formLayout = new QFormLayout;
    formLayout->addRow(QStringLiteral("学号 *"), m_studentNoEdit);
    formLayout->addRow(QStringLiteral("姓名 *"), m_nameEdit);
    formLayout->addRow(QStringLiteral("性别"), m_genderCombo);
    formLayout->addRow(QStringLiteral("年龄"), m_ageSpin);
    formLayout->addRow(QStringLiteral("专业"), m_majorEdit);
    formLayout->addRow(QStringLiteral("电话"), m_phoneEdit);
    formLayout->addRow(QStringLiteral("邮箱"), m_emailEdit);
    formLayout->addRow(QStringLiteral("地址"), m_addressEdit);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &StudentDialog::validateAndAccept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &StudentDialog::reject);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(buttonBox);
    setLayout(mainLayout);
    resize(420, 320);
}

void StudentDialog::setStudent(const Student &student)
{
    m_id = student.id;
    m_studentNoEdit->setText(student.studentNo);
    m_nameEdit->setText(student.name);

    const int genderIndex = m_genderCombo->findText(student.gender);
    if (genderIndex >= 0) {
        m_genderCombo->setCurrentIndex(genderIndex);
    }

    m_ageSpin->setValue(student.age);
    m_majorEdit->setText(student.major);
    m_phoneEdit->setText(student.phone);
    m_emailEdit->setText(student.email);
    m_addressEdit->setText(student.address);
}

Student StudentDialog::student() const
{
    Student student;
    student.id = m_id;
    student.studentNo = m_studentNoEdit->text().trimmed();
    student.name = m_nameEdit->text().trimmed();
    student.gender = m_genderCombo->currentText();
    student.age = m_ageSpin->value();
    student.major = m_majorEdit->text().trimmed();
    student.phone = m_phoneEdit->text().trimmed();
    student.email = m_emailEdit->text().trimmed();
    student.address = m_addressEdit->text().trimmed();
    return student;
}

void StudentDialog::validateAndAccept()
{
    if (m_studentNoEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("校验失败"), QStringLiteral("学号不能为空。"));
        m_studentNoEdit->setFocus();
        return;
    }

    if (m_nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("校验失败"), QStringLiteral("姓名不能为空。"));
        m_nameEdit->setFocus();
        return;
    }

    const QString email = m_emailEdit->text().trimmed();
    if (!email.isEmpty() && !email.contains(QLatin1Char('@'))) {
        QMessageBox::warning(this, QStringLiteral("校验失败"), QStringLiteral("邮箱格式不正确。"));
        m_emailEdit->setFocus();
        return;
    }

    accept();
}
