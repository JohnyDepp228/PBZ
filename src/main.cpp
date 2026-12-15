#include "loginwindow.h"

#include <QApplication>
#include <iostream>

int main(int argc, char *argv[])
{
    try{
        QApplication a(argc, argv);
        LoginWindow w;
        w.show();
        return QCoreApplication::exec();
    }
    catch(const std::string &msg){
        std::cout << msg;
    }
    catch(...){
        std::cout << "Unknown error";
    }

}
