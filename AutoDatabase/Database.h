#ifndef DATABASE_H
#define DATABASE_H

#include <vector>
#include <string>
#include "Car.h"

class Database {
private:
    std::vector<Car> cars;
    std::string filename;

public:
    Database(const std::string& fname);

    void load();
    void save();
    void showAll();
    void add();
    void remove();
    void sortByReg();
    void searchByReg();
    void filterByYear();
    void task1_Notify(int years);
    void task2_ExtractByBrands();
    int getSize() const;
};

#endif