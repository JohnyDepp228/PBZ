#include "dboperations.h"
#include <iostream>

int main(){
    try{
        DBOperations db;
        db.AddToDB("lox", "Bicycle",100);

        DBData data;

        data =  db.ReadFormDB("lox");

        std::cout << "Name\t "<< data.name << "\tPrice\t" << data.price<< "\tStaff\t" << data.staff << "\tData of rent\t" << data.dateOfRent << std::endl;

        db.UpdateInDB("lox", "luzi", 1000);

        data =  db.ReadFormDB("lox");

        std::cout << "Name\t "<< data.name << "\tPrice\t" << data.price<< "\tStaff\t" << data.staff;

        db.DelFromDB("lox");

    }
    catch(std::string &msg){
        std::cout << msg;
    }
   
}