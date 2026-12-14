#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QMainWindow>
#include <string>
#include "mainwindow.h"
#include "userwindow.h"
#include <QMessageBox>

namespace Ui {
class LoginWindow;
}

class LoginWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

private slots:
    void on_Enter_clicked();

private:
    Ui::LoginWindow *ui;
    std::string adminName = "Admin";
    std::string adminPassword = "3421";

    std::string userName = "User";
    std::string userPassword = "4321";


    MainWindow *window;

    UserWindow *user;
};

#endif // LOGINWINDOW_H
