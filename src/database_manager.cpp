#include "database_manager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

DatabaseManager& DatabaseManager::instance()
{
    static DatabaseManager instance;
    return instance;
}

DatabaseManager::DatabaseManager()
{
}

DatabaseManager::~DatabaseManager()
{
    closeDatabase();
}

bool DatabaseManager::openDatabase(const QString& path)
{
    if (QSqlDatabase::contains("qt_sql_default_connection")) {
        m_db = QSqlDatabase::database("qt_sql_default_connection");
    } else {
        m_db = QSqlDatabase::addDatabase("QSQLITE");
    }
    m_db.setDatabaseName(path);

    if (!m_db.open()) {
        qWarning() << "Error: connection with database fail:" << m_db.lastError().text();
        return false;
    }
    return true;
}

void DatabaseManager::closeDatabase()
{
    if (m_db.isOpen()) {
        m_db.close();
    }
}

bool DatabaseManager::initSchema()
{
    QSqlQuery query(m_db);
    bool success = query.exec(
        "CREATE TABLE IF NOT EXISTS contacts ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "mobile TEXT NOT NULL,"
        "email TEXT,"
        "birthday DATE"
        ")"
    );
    if (!success) {
        qWarning() << "Couldn't create the table 'contacts':" << query.lastError().text();
    }
    return success;
}

QList<Contact> DatabaseManager::getAllContacts() const
{
    QList<Contact> list;
    QSqlQuery query(m_db);
    if (query.exec("SELECT id, name, mobile, email, birthday FROM contacts ORDER BY name ASC")) {
        while (query.next()) {
            Contact c;
            c.id = query.value("id").toInt();
            c.name = query.value("name").toString();
            c.mobile = query.value("mobile").toString();
            c.email = query.value("email").toString();
            c.birthday = query.value("birthday").toDate();
            list.append(c);
        }
    } else {
        qWarning() << "Select all contacts failed:" << query.lastError().text();
    }
    return list;
}

bool DatabaseManager::addContact(const Contact& contact)
{
    QSqlQuery query(m_db);
    query.prepare("INSERT INTO contacts (name, mobile, email, birthday) VALUES (:name, :mobile, :email, :birthday)");
    query.bindValue(":name", contact.name);
    query.bindValue(":mobile", contact.mobile);
    query.bindValue(":email", contact.email);
    query.bindValue(":birthday", contact.birthday);

    if (!query.exec()) {
        qWarning() << "Insert contact failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::updateContact(const Contact& contact)
{
    QSqlQuery query(m_db);
    query.prepare("UPDATE contacts SET name=:name, mobile=:mobile, email=:email, birthday=:birthday WHERE id=:id");
    query.bindValue(":name", contact.name);
    query.bindValue(":mobile", contact.mobile);
    query.bindValue(":email", contact.email);
    query.bindValue(":birthday", contact.birthday);
    query.bindValue(":id", contact.id);

    if (!query.exec()) {
        qWarning() << "Update contact failed:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::deleteContact(int id)
{
    QSqlQuery query(m_db);
    query.prepare("DELETE FROM contacts WHERE id=:id");
    query.bindValue(":id", id);
    if (!query.exec()) {
        qWarning() << "Delete contact failed:" << query.lastError().text();
        return false;
    }
    return true;
}

Contact DatabaseManager::getContact(int id) const
{
    Contact c;
    QSqlQuery query(m_db);
    query.prepare("SELECT id, name, mobile, email, birthday FROM contacts WHERE id=:id");
    query.bindValue(":id", id);
    if (query.exec() && query.next()) {
        c.id = query.value("id").toInt();
        c.name = query.value("name").toString();
        c.mobile = query.value("mobile").toString();
        c.email = query.value("email").toString();
        c.birthday = query.value("birthday").toDate();
    }
    return c;
}
