#include "dboperations.h"
#include <iostream>

int main(){
    try{
        DBOperations db;
        db.AddToDB("lox", "Bicycle",100);
    }
    catch(std::string &msg){
        std::cout << msg;
    }
   
}