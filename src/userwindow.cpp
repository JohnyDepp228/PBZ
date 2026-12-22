#include "userwindow.h"
#include "ui_userwindow.h"

UserWindow::UserWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::UserWindow)
{
    ui->setupUi(this);
}

UserWindow::~UserWindow()
{
    delete ui;
}

void UserWindow::on_Find_clicked()
{
    QString name = ui->name_4->text();

    if(name.isEmpty()){
        QMessageBox::warning(this,"Invalid data","Can't find from DB cause of empty field");
    }
    else{
        this->usersData = db.ReadFormDB(name.toStdString());
        ui->name_4->clear();
        ui->foundname->setText(QString::fromStdString(usersData.name));
        ui->foundstaff->setText(QString::fromStdString(usersData.staff));
        ui->foundprice->setText(QString::number(usersData.price));
        ui->founddata->setText(QString::fromStdString(usersData.dateOfRent));
        ui->foundnumber->setText(QString::fromStdString(usersData.number));
    }
}


void UserWindow::on_addtodb_clicked()
{
    DBData red;
    QString name = ui->name->text();

    QString staff = ui->staff->text();

    QString price = "NONE";

    QString number = ui->number->text();
    if(name.isEmpty() || staff.isEmpty() || price.isEmpty() || number.isEmpty()){
        QMessageBox::warning(this,"Invalid data","Can't add to DB cause of empty field");
    }
    else{
        red = db.ReadFormDB(name.toStdString());
        if(!red.name.empty()){
            QMessageBox::warning(this,"Invalid data","Can't add to DB same name");
            ui->name->clear();
            ui->staff->clear();
            ui->number->clear();
        }
        else{
            if(db.AddToDB(name.toStdString(),staff.toStdString(),price.toInt(),number.toStdString()) != 0){
                QMessageBox::warning(this,"Invalid data","Can't add to DB: item is rented or number belongs to another item");
                return;
            }
            ui->name->clear();
            ui->staff->clear();
            ui->number->clear();
        }
    }
}




