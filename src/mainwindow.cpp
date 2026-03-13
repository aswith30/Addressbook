#include "mainwindow.h"
#include "database_manager.h"
#include "contactdialog.h"
#include <QHeaderView>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    DatabaseManager::instance().openDatabase();
    DatabaseManager::instance().initSchema();

    setupUi();
    loadContacts();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUi()
{
    setWindowTitle("Addressbook Manager");
    resize(800, 600);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    contactsTable = new QTableWidget(this);
    contactsTable->setColumnCount(5);
    contactsTable->setHorizontalHeaderLabels({"ID", "Name", "Mobile", "Email", "Birthday"});
    contactsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    contactsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    contactsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    contactsTable->horizontalHeader()->setStretchLastSection(true);
    contactsTable->hideColumn(0); // Hide ID column

    mainLayout->addWidget(contactsTable);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    btnAdd = new QPushButton("Add", this);
    btnEdit = new QPushButton("Edit", this);
    btnDelete = new QPushButton("Delete", this);

    buttonLayout->addWidget(btnAdd);
    buttonLayout->addWidget(btnEdit);
    buttonLayout->addWidget(btnDelete);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);

    connect(btnAdd, &QPushButton::clicked, this, &MainWindow::onAddClicked);
    connect(btnEdit, &QPushButton::clicked, this, &MainWindow::onEditClicked);
    connect(btnDelete, &QPushButton::clicked, this, &MainWindow::onDeleteClicked);
}

void MainWindow::loadContacts()
{
    contactsTable->clearContents();
    contactsTable->setRowCount(0);

    QList<Contact> contacts = DatabaseManager::instance().getAllContacts();
    contactsTable->setRowCount(contacts.size());

    for (int i = 0; i < contacts.size(); ++i) {
        const Contact &c = contacts.at(i);
        
        QTableWidgetItem *idItem = new QTableWidgetItem(QString::number(c.id));
        idItem->setData(Qt::UserRole, c.id);

        contactsTable->setItem(i, 0, idItem);
        contactsTable->setItem(i, 1, new QTableWidgetItem(c.name));
        contactsTable->setItem(i, 2, new QTableWidgetItem(c.mobile));
        contactsTable->setItem(i, 3, new QTableWidgetItem(c.email));
        contactsTable->setItem(i, 4, new QTableWidgetItem(c.birthday.toString(Qt::ISODate)));
    }
}

void MainWindow::onAddClicked()
{
    ContactDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Contact c = dialog.getContact();
        if (DatabaseManager::instance().addContact(c)) {
            loadContacts();
        } else {
            QMessageBox::warning(this, "Error", "Failed to add contact.");
        }
    }
}

void MainWindow::onEditClicked()
{
    int row = contactsTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Select Contact", "Please select a contact to edit.");
        return;
    }

    int id = contactsTable->item(row, 0)->data(Qt::UserRole).toInt();
    Contact c = DatabaseManager::instance().getContact(id);

    ContactDialog dialog(this);
    dialog.setContact(c);

    if (dialog.exec() == QDialog::Accepted) {
        Contact updatedContact = dialog.getContact();
        updatedContact.id = id;
        if (DatabaseManager::instance().updateContact(updatedContact)) {
            loadContacts();
        } else {
            QMessageBox::warning(this, "Error", "Failed to update contact.");
        }
    }
}

void MainWindow::onDeleteClicked()
{
    int row = contactsTable->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Select Contact", "Please select a contact to delete.");
        return;
    }

    int id = contactsTable->item(row, 0)->data(Qt::UserRole).toInt();
    QString name = contactsTable->item(row, 1)->text();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirm Delete", 
                                  "Are you sure you want to delete " + name + "?",
                                  QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        if (DatabaseManager::instance().deleteContact(id)) {
            loadContacts();
        } else {
            QMessageBox::warning(this, "Error", "Failed to delete contact.");
        }
    }
}
