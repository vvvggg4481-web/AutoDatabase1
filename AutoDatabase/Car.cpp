#include "Car.h"
#include <iostream>

using namespace std;

Car::Car() : yearMade(0), regDate(1, 1, 2000) {}

Car::Car(string reg, string br, string man, unsigned short ym, Date rd, string col)
    : regNumber(reg), brand(br), manufacturer(man), yearMade(ym), regDate(rd), color(col) {
}

// геттеры
string Car::getRegNumber() const { return regNumber; }
string Car::getBrand() const { return brand; }
string Car::getManufacturer() const { return manufacturer; }
unsigned short Car::getYearMade() const { return yearMade; }
Date Car::getRegDate() const { return regDate; }
string Car::getColor() const { return color; }

// для вывода на экран
void Car::print() const {
    cout << regNumber << " | " << brand << " | " << manufacturer << " | "
        << yearMade << " | " << regDate.toString() << " | " << color << endl;
}

// для сохранения в csv
string Car::toCSV() const {
    return regNumber + "," + brand + "," + manufacturer + "," + to_string(yearMade) + "," +
        to_string(regDate.day) + "." + to_string(regDate.month) + "." + to_string(regDate.year) + "," +
        color;
}

// для сортировки
bool Car::operator<(const Car& other) const {
    return regNumber < other.regNumber;
}