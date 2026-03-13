#include "contactdialog.h"
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QRegularExpression>
#include <QRegularExpressionValidator>

ContactDialog::ContactDialog(QWidget *parent)
    : QDialog(parent)
{
    setupUi();
    setWindowTitle("Contact Details");
}

void ContactDialog::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QFormLayout *formLayout = new QFormLayout();

    editName = new QLineEdit(this);
    editName->setPlaceholderText("Full Name");
    
    editMobile = new QLineEdit(this);
    editMobile->setPlaceholderText("Mobile Number (e.g. +1234567890)");
    
    // Validate mobile to allow optional + and digits
    QRegularExpression rxMobile("^\\+?[0-9]{7,15}$");
    QValidator *mobileValidator = new QRegularExpressionValidator(rxMobile, this);
    editMobile->setValidator(mobileValidator);

    editEmail = new QLineEdit(this);
    editEmail->setPlaceholderText("Email Address");
    
    // Validate email
    QRegularExpression rxEmail("^[a-zA-Z0-9_.+-]+@[a-zA-Z0-9-]+\\.[a-zA-Z0-9-.]+$");
    QValidator *emailValidator = new QRegularExpressionValidator(rxEmail, this);
    editEmail->setValidator(emailValidator);

    editBirthday = new QDateEdit(this);
    editBirthday->setCalendarPopup(true);
    editBirthday->setDate(QDate::currentDate());

    formLayout->addRow("Name <font color='red'>*</font>:", editName);
    formLayout->addRow("Mobile <font color='red'>*</font>:", editMobile);
    formLayout->addRow("Email:", editEmail);
    formLayout->addRow("Birthday:", editBirthday);

    mainLayout->addLayout(formLayout);

    lblError = new QLabel(this);
    lblError->setStyleSheet("color: red;");
    lblError->hide();
    mainLayout->addWidget(lblError);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    btnSave = new QPushButton("Save", this);
    btnCancel = new QPushButton("Cancel", this);

    buttonLayout->addStretch();
    buttonLayout->addWidget(btnSave);
    buttonLayout->addWidget(btnCancel);
    mainLayout->addLayout(buttonLayout);

    connect(btnSave, &QPushButton::clicked, this, &ContactDialog::validateForm);
    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);
}

void ContactDialog::setContact(const Contact &contact)
{
    editName->setText(contact.name);
    editMobile->setText(contact.mobile);
    editEmail->setText(contact.email);
    if (contact.birthday.isValid()) {
        editBirthday->setDate(contact.birthday);
    }
}

Contact ContactDialog::getContact() const
{
    Contact c;
    c.name = editName->text().trimmed();
    c.mobile = editMobile->text().trimmed();
    c.email = editEmail->text().trimmed();
    c.birthday = editBirthday->date();
    return c;
}

void ContactDialog::validateForm()
{
    if (editName->text().trimmed().isEmpty()) {
        lblError->setText("Name is required.");
        lblError->show();
        return;
    }
    
    if (editMobile->text().trimmed().isEmpty()) {
        lblError->setText("Mobile number is required.");
        lblError->show();
        return;
    }

    if (!editMobile->hasAcceptableInput()) {
        lblError->setText("Invalid mobile number format.");
        lblError->show();
        return;
    }

    if (!editEmail->text().trimmed().isEmpty() && !editEmail->hasAcceptableInput()) {
        lblError->setText("Invalid email format.");
        lblError->show();
        return;
    }

    accept();
}
