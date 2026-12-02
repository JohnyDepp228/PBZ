#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

}

MainWindow::~MainWindow()
{
    delete ui;
}




void MainWindow::on_addtodb_clicked()
{
   QString name = ui->name->text();
    QString staff = ui->staff->text();
    QString price = ui->price->text();
    db.AddToDB(name.toStdString(),staff.toStdString(),price.toInt());
}

