#include "loginwindow.h"
#include "ui_loginwindow.h"

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

void LoginWindow::on_Enter_clicked()
{
    if(ui->Login->text().toStdString() == this->adminName && ui->Password->text().toStdString() == this->adminPassword){
        window = new MainWindow;
        window->show();
        this->hide();
    }
    else if(ui->Login->text().toStdString() == this->userName && ui->Password->text().toStdString() == this->userPassword){
        user = new UserWindow;
        user->show();
        this->hide();
    }
    else{
        QMessageBox::warning(this,"Incorrect Login/Password","You enterd inccorect user data");
        ui->Login->clear();
        ui->Password->clear();
    }
}

