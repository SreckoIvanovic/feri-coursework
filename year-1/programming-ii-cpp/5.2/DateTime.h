#ifndef DATETIME_H
#define DATETIME_H

#include <string>

class DateTime {
private:
    unsigned int day;
    unsigned int month;
    unsigned int year;
    unsigned int hour;     // 0-23
    unsigned int minutes;  // 0-59
    unsigned int seconds;  // 0-59
    static int timeZone; // Staticka varijabla

public:
    // Konstruktor (ne prima timeZone, inicijalizira se na 1)
    DateTime(unsigned int day, unsigned int month, unsigned int year,
             unsigned int hour, unsigned int minutes, unsigned int seconds);
    unsigned int getDay() const;

    // Staticke metode

    static DateTime getCurrentTime();
    static bool isValid(unsigned int day, unsigned int month, unsigned int year,
                        unsigned int hours, unsigned int minutes, unsigned int seconds);
    static int getDifferenceDays(const DateTime& d1, const DateTime& d2);

    // Metode za vremensku zonu (instance metode)
    int getTimeZone() const;
    static void setTimeZone(int tz); // Staticka metoda


    // Pretvorba u string
    std::string toString() const;
};

#endif