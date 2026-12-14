#ifndef USERWINDOW_H
#define USERWINDOW_H

#include <QMainWindow>
#include "dboperations.h"
#include <QMessageBox>
#include <vector>

namespace Ui {
class UserWindow;
}

class UserWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit UserWindow(QWidget *parent = nullptr);
    ~UserWindow();

private slots:
    void on_Find_clicked();

    void on_addtodb_clicked();


private:
    Ui::UserWindow *ui;
    DBOperations db;
    DBData usersData;
};

#endif // USERWINDOW_H
