#ifndef DATETIME_H
#define DATETIME_H

#include <string>
#include "InvalidDateTimeException.h"

class DateTime {
private:
    unsigned int day;
    unsigned int month;
    unsigned int year;
    unsigned int hour;
    unsigned int minutes;
    unsigned int seconds;

public:
    // Konstruktor koji postavlja sve vrednosti pri kreiranju objekta
    DateTime(unsigned int day, unsigned int month, unsigned int year,
             unsigned int hour, unsigned int minutes, unsigned int seconds);

    // Getter metode
    unsigned int getDay() const { return day; }
    unsigned int getMonth() const { return month; }
    unsigned int getYear() const { return year; }
    unsigned int getHour() const { return hour; }
    unsigned int getMinutes() const { return minutes; }
    unsigned int getSeconds() const { return seconds; }

    // Setter metode
    void setDay(unsigned int d) { day = d; }
    void setMonth(unsigned int m) { month = m; }
    void setYear(unsigned int y) { year = y; }
    void setHour(unsigned int h) { hour = h; }
    void setMinutes(unsigned int m) { minutes = m; }
    void setSeconds(unsigned int s) { seconds = s; }

    std::string toString() const;
};

#endif