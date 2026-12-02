#include "dboperations.h"
#include <iostream>

int main(){
    try{
        DBOperations db;
        db.AddToDB("lox", "Bicycle",100);

        DBData data;

       data =  db.ReadFormDB("lox");

        std::cout << "Name\t "<< data.name << "\tPrice\t" << data.price<< "\tStaff\t" << data.staff;

    }
    catch(std::string &msg){
        std::cout << msg;
    }
   
}