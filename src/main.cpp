#include "dboperations.h"
#include <iostream>

int main(){
    try{
        DBOperations db;
        db.OpenDB();
    }
    catch(std::string &msg){
        std::cout << msg;
    }
   
}