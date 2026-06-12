#pragma once

#include "student.h"

#include <QDialog>

class QComboBox;
class QLineEdit;
class QSpinBox;

class StudentDialog : public QDialog
{
    Q_OBJECT

public:
    explicit StudentDialog(QWidget *parent = nullptr);

    void setStudent(const Student &student);
    Student student() const;

private slots:
    void validateAndAccept();

private:
    qlonglong m_id = 0;
    QLineEdit *m_studentNoEdit = nullptr;
    QLineEdit *m_nameEdit = nullptr;
    QComboBox *m_genderCombo = nullptr;
    QSpinBox *m_ageSpin = nullptr;
    QLineEdit *m_majorEdit = nullptr;
    QLineEdit *m_phoneEdit = nullptr;
    QLineEdit *m_emailEdit = nullptr;
    QLineEdit *m_addressEdit = nullptr;
};
