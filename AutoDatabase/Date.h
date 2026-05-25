#ifndef DATE_H
#define DATE_H

#include <string>

struct Date {
    int day, month, year;
    Date(int d = 1, int m = 1, int y = 2000);
    std::string toString() const;
};

#endif