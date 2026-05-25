#ifndef CAR_H
#define CAR_H

#include <string>
#include "Date.h"

class Car {
private:
    std::string regNumber;
    std::string brand;
    std::string manufacturer;
    unsigned short yearMade;
    Date regDate;
    std::string color;

public:
    Car();
    Car(std::string reg, std::string br, std::string man, unsigned short ym, Date rd, std::string col);

    std::string getRegNumber() const;
    std::string getBrand() const;
    std::string getManufacturer() const;
    unsigned short getYearMade() const;
    Date getRegDate() const;
    std::string getColor() const;

    void print() const;
    std::string toCSV() const;
    bool operator<(const Car& other) const;
};

#endif