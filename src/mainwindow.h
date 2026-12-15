#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "dboperations.h"
#include <QMessageBox>
#include <vector>
#include <QDialog>
#include <QVBoxLayout>
#include <QListWidget>
#include <QListWidgetItem>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:


    void on_addtodb_clicked();

    void on_Update_clicked();

    void on_Delete_clicked();

    void on_Find_clicked();

    void on_pushButton_clicked();

private:
    Ui::MainWindow *ui;
    DBOperations db;
    DBData usersData;
};
#endif // MAINWINDOW_H
