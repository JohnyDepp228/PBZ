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
                ui->price->clear();
                ui->number->clear();
            }
            else{
                if(db.AddToDB(name.toStdString(),staff.toStdString(),price.toInt(),number.toStdString()) != 0){
                    QMessageBox::warning(this,"Invalid data","Can't add to DB: item is rented or number belongs to another item");
                    return;
                }
                ui->name->clear();
                ui->staff->clear();
                ui->price->clear();
                ui->number->clear();
            }
        }
}


void MainWindow::on_Update_clicked()
{
    QString name_2 = ui->name_2->text();

    QString staff_2 = ui->staff_2->text();

    QString price_2 = ui->price_2->text();

     QString number = ui->number_2->text();
    if(name_2.isEmpty() || staff_2.isEmpty() || price_2.isEmpty() || number.isEmpty()){
        QMessageBox::warning(this,"Invalid data","Can't add to DB cause of empty field");
    }
    else{
        if(db.UpdateInDB(name_2.toStdString(),staff_2.toStdString(),price_2.toInt(),number.toStdString()) != 0){
            QMessageBox::warning(this,"Invalid data","Can't update: record not found or item is rented");
            return;
        }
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
        ui->foundnumber->setText(QString::fromStdString(usersData.number));
    }
}


void MainWindow::on_pushButton_clicked()
{
    try {
        std::vector<DBData> allData = db.ReadAllFromDB();

        QDialog *dialog = new QDialog(this);
        dialog->setWindowTitle("Все записи из БД");
        dialog->resize(650, 400);
        dialog->setAttribute(Qt::WA_DeleteOnClose);

        QVBoxLayout *layout = new QVBoxLayout(dialog);
        QListWidget *listWidget = new QListWidget(dialog);
        layout->addWidget(listWidget);

        for (const auto &item : allData) {
            QString rowText = QString("Имя: %1 | Персонал: %2 | Цена: %3 | Номер: %4 | Дата: %5")
                                  .arg(QString::fromStdString(item.name))
                                  .arg(QString::fromStdString(item.staff))
                                  .arg(item.price)
                                  .arg(QString::fromStdString(item.number))
                                  .arg(QString::fromStdString(item.dateOfRent));

            QListWidgetItem *listItem = new QListWidgetItem(rowText);

            if (item.price == 0) {
                listItem->setForeground(Qt::red);
            }

            listWidget->addItem(listItem);
        }


        dialog->exec();

    } catch (const std::string &err) {
        QMessageBox::warning(this, "Ошибка БД", QString::fromStdString(err));
    }
}


