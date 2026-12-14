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
    DBData red;
    QString name = ui->name->text();

    QString staff = ui->staff->text();

    QString price = ui->price->text();
        if(name.isEmpty() || staff.isEmpty() || price.isEmpty()){
            QMessageBox::warning(this,"Invalid data","Can't add to DB cause of empty field");
        }
        else{
            red = db.ReadFormDB(name.toStdString());
            if(!red.name.empty()){
                QMessageBox::warning(this,"Invalid data","Can't add to DB same name");
                ui->name->clear();
                ui->staff->clear();
                ui->price->clear();
            }
            else{
                db.AddToDB(name.toStdString(),staff.toStdString(),price.toInt());
                ui->name->clear();
                ui->staff->clear();
                ui->price->clear();
            }
        }
}


void MainWindow::on_Update_clicked()
{
    QString name_2 = ui->name_2->text();

    QString staff_2 = ui->staff_2->text();

    QString price_2 = ui->price_2->text();
    if(name_2.isEmpty() || staff_2.isEmpty() || price_2.isEmpty()){
        QMessageBox::warning(this,"Invalid data","Can't add to DB cause of empty field");
    }
    else{
        db.UpdateInDB(name_2.toStdString(),staff_2.toStdString(),price_2.toInt());
        ui->name_2->clear();
        ui->staff_2->clear();
        ui->price_2->clear();
    }
}


void MainWindow::on_Delete_clicked()
{
    QString name_3 = ui->name_3->text();


    if(name_3.isEmpty()){
        QMessageBox::warning(this,"Invalid data","Can't delete from DB cause of empty field");
    }
    else{
        db.DelFromDB(name_3.toStdString());
        ui->name_3->clear();
    }
}


void MainWindow::on_Find_clicked()
{
    QString name = ui->name_4->text();


    if(name.isEmpty()){
        QMessageBox::warning(this,"Invalid data","Can't find from DB cause of empty field");
    }
    else{
        this->usersData = (db.ReadFormDB(name.toStdString()));
        ui->name_4->clear();
        ui->foundname->setText(QString::fromStdString(usersData.name));
        ui->foundstaff->setText(QString::fromStdString(usersData.staff));
        ui->foundprice->setText(QString::number(usersData.price));
        ui->founddata->setText(QString::fromStdString(usersData.dateOfRent));
    }
}

