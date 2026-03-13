QT += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = addressbook
TEMPLATE = app

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/contactdialog.cpp \
    src/database_manager.cpp

HEADERS += \
    src/mainwindow.h \
    src/contactdialog.h \
    src/database_manager.h \
    src/contact.h

INCLUDEPATH += src

# Default rules for deployment.
target.path = /usr/bin
INSTALLS += target
