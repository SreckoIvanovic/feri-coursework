#include "Date.h"
#include "UnparsableDateException.h"

Date::Date(unsigned int d, unsigned int m, unsigned int y) {
    this->day = d;
    this->month = m;
    this->year = y;
}

unsigned int Date::getDay() const {
    return this->day;
}

unsigned int Date::getMonth() const {
    return this->month;
}

unsigned int Date::getYear() const {
    return this->year;
}

bool checkDigits(std::string str){
    for(int i = 0; i < str.length(); i++){
        if(!isdigit(str[i]))
            return false;
    }
    return true;
}

Date Date::GetDateFromString(std::string date) {
    if(date.length() != 10)
        throw UnparseableDateException(date);

    std::string day = date.substr(0, 2);
    std::string month = date.substr(3, 2);
    std::string year = date.substr(6, 4);

    if(!(checkDigits(day) && checkDigits(month) && checkDigits(year)))
        throw UnparseableDateException(date);

    return Date(stoi(day), stoi(month), stoi(year));
}