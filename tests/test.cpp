#include "../src/dboperations.h"
#include <gtest/gtest.h>


TEST(DBoperationsClass, ADD) {
    DBOperations db(":memory:");
    DBData data;
    try{
        std::string test = "test1";
        db.AddToDB(test, "test1", 10, "01");
        data = db.ReadFormDB(test);
        ASSERT_EQ(data.name, test);
    }
    catch(std::string &msg){
        FAIL() << msg;
    }
}

TEST(DBoperationsClass, Delete) {
   
    DBOperations db(":memory:");
    DBData data;
    try{
        std::string test = "test2";
        db.AddToDB(test, "test1", 10, "01");
        db.DelFromDB(test);
        data = db.ReadFormDB(test);
        ASSERT_NE(data.name, test);
    }
    catch(std::string &msg){
        FAIL() << msg;
    }
}

TEST(DBoperationsClass, Update){

   DBOperations db(":memory:");
   DBData data;
    try{
        std::string test = "test1";
        std::string testStaff = "test3";
        db.AddToDB(test, "test1", 10, "01");
        db.UpdateInDB(test,testStaff,0,"01");
        data = db.ReadFormDB(test);
        ASSERT_EQ(data.staff, testStaff);
        ASSERT_EQ(data.price, 0);
    }
    catch(std::string &msg){
        FAIL() << msg;
    }
}


