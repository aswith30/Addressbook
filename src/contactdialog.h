#ifndef CONTACTDIALOG_H
#define CONTACTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QDateEdit>
#include <QPushButton>
#include <QLabel>
#include "contact.h"

class ContactDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ContactDialog(QWidget *parent = nullptr);
    
    void setContact(const Contact &contact);
    Contact getContact() const;

private slots:
    void validateForm();

private:
    void setupUi();

    QLineEdit *editName;
    QLineEdit *editMobile;
    QLineEdit *editEmail;
    QDateEdit *editBirthday;

    QPushButton *btnSave;
    QPushButton *btnCancel;
    QLabel *lblError;
};

#endif // CONTACTDIALOG_H
