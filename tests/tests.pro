QT += testlib core sql
QT -= gui

TARGET = tst_database_manager
TEMPLATE = app

SOURCES += tst_database_manager.cpp \
           ../src/database_manager.cpp

HEADERS += ../src/database_manager.h \
           ../src/contact.h

INCLUDEPATH += ../src
