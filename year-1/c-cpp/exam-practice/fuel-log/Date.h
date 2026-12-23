#ifndef PRIPRAVEPROGA_DATE_H
#define PRIPRAVEPROGA_DATE_H
#include <iostream>

class Date {
private:
    unsigned int day;
    unsigned int month;
    unsigned int year;
public:
    Date(unsigned int d, unsigned int m, unsigned int y);
    Date(){};

    unsigned int getDay() const;
    unsigned int getMonth() const;
    unsigned int getYear() const;

    static Date GetDateFromString(std::string date);
};


#endif //PRIPRAVEPROGA_DATE_H
