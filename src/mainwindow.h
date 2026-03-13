#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void loadContacts();
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();

private:
    void setupUi();

    QTableWidget *contactsTable;
    QPushButton *btnAdd;
    QPushButton *btnEdit;
    QPushButton *btnDelete;
};

#endif // MAINWINDOW_H
