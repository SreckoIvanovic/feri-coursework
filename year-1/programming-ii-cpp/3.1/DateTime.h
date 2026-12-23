#ifndef DATETIME_H
#define DATETIME_H
#include <string>

class DateTime {
private:
    unsigned int day;
    unsigned int month;
    unsigned int year;
    unsigned int hour;
    unsigned int minutes;
    unsigned int seconds;
    static int timeZone;

public:
    DateTime(unsigned int day, unsigned int month, unsigned int year,
             unsigned int hour, unsigned int minutes, unsigned int seconds);

    std::string toString() const;
    static bool isValid(unsigned int day, unsigned int month, unsigned int year,
                        unsigned int hours, unsigned int minutes, unsigned int seconds);

    static int getTimeZone();
    static void setTimeZone(int tz);

    //metoda koja vraća broj dana između dva datuma
    static int daysBetween(const DateTime& dt1, const DateTime& dt2);
};

#endif // DATETIME_H
