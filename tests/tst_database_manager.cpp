#include <QtTest>
#include <QCoreApplication>
#include "database_manager.h"
#include <QFile>

class DatabaseManagerTest : public QObject
{
    Q_OBJECT

public:
    DatabaseManagerTest() {}
    ~DatabaseManagerTest() {}

private slots:
    void initTestCase();
    void cleanupTestCase();
    
    void testInitialEmptyList();
    void testAddContact();
    void testUpdateContact();
    void testDeleteContact();

private:
    QString dbPath = "test_addressbook.db";
};

void DatabaseManagerTest::initTestCase()
{
    QFile::remove(dbPath); // Ensure clean state
    QVERIFY(DatabaseManager::instance().openDatabase(dbPath));
    QVERIFY(DatabaseManager::instance().initSchema());
}

void DatabaseManagerTest::cleanupTestCase()
{
    DatabaseManager::instance().closeDatabase();
    QFile::remove(dbPath);
}

void DatabaseManagerTest::testInitialEmptyList()
{
    auto contacts = DatabaseManager::instance().getAllContacts();
    QVERIFY(contacts.isEmpty());
}

void DatabaseManagerTest::testAddContact()
{
    Contact c;
    c.name = "John Doe";
    c.mobile = "+123456789";
    c.email = "john@example.com";
    c.birthday = QDate(1990, 1, 1);

    QVERIFY(DatabaseManager::instance().addContact(c));

    auto contacts = DatabaseManager::instance().getAllContacts();
    QCOMPARE(contacts.size(), 1);
    QCOMPARE(contacts.at(0).name, QString("John Doe"));
    QCOMPARE(contacts.at(0).mobile, QString("+123456789"));
}

void DatabaseManagerTest::testUpdateContact()
{
    auto contacts = DatabaseManager::instance().getAllContacts();
    QVERIFY(!contacts.isEmpty());
    
    Contact c = contacts.at(0);
    c.name = "Jane Doe";
    c.email = "jane@example.com";
    
    QVERIFY(DatabaseManager::instance().updateContact(c));

    Contact updated = DatabaseManager::instance().getContact(c.id);
    QCOMPARE(updated.name, QString("Jane Doe"));
    QCOMPARE(updated.email, QString("jane@example.com"));
    QCOMPARE(updated.mobile, QString("+123456789")); // should remain same
}

void DatabaseManagerTest::testDeleteContact()
{
    auto contacts = DatabaseManager::instance().getAllContacts();
    QVERIFY(!contacts.isEmpty());
    
    int id = contacts.at(0).id;
    QVERIFY(DatabaseManager::instance().deleteContact(id));
    
    contacts = DatabaseManager::instance().getAllContacts();
    QVERIFY(contacts.isEmpty());
}

QTEST_MAIN(DatabaseManagerTest)

#include "tst_database_manager.moc"
