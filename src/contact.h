#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QDate>

struct Contact {
    int id = -1;
    QString name;
    QString mobile;
    QString email;
    QDate birthday;
};

#endif // CONTACT_H
