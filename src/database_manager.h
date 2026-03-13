#ifndef DATABASE_MANAGER_H
#define DATABASE_MANAGER_H

#include <QSqlDatabase>
#include <QList>
#include <QString>
#include "contact.h"

class DatabaseManager
{
public:
    static DatabaseManager& instance();

    bool openDatabase(const QString& path = "addressbook.db");
    void closeDatabase();

    bool initSchema(); // Creates table if it does not exist (fallback if Alembic not used directly)
    
    QList<Contact> getAllContacts() const;
    bool addContact(const Contact& contact);
    bool updateContact(const Contact& contact);
    bool deleteContact(int id);
    Contact getContact(int id) const;

private:
    DatabaseManager();
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    QSqlDatabase m_db;
};

#endif // DATABASE_MANAGER_H
