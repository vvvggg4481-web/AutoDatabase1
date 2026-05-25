#include "Date.h"

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {}

std::string Date::toString() const {
    std::string d = (day < 10 ? "0" : "") + std::to_string(day);
    std::string m = (month < 10 ? "0" : "") + std::to_string(month);
    return d + "." + m + "." + std::to_string(year);
}