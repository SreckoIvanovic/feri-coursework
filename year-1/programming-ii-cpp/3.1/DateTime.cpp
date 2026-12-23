#include "DateTime.h"
#include <sstream>
#include <cmath>

// Inicijalizacija statičke promenljive timeZone
int DateTime::timeZone = 1;

DateTime::DateTime(unsigned int day, unsigned int month, unsigned int year,
                   unsigned int hour, unsigned int minutes, unsigned int seconds) {
    if (isValid(day, month, year, hour, minutes, seconds)) {
        this->day = day;
        this->month = month;
        this->year = year;
        this->hour = hour;
        this->minutes = minutes;
        this->seconds = seconds;
    } else {
        // Podrazumevana vrednost za nevalidan datum
        this->day = 1;
        this->month = 1;
        this->year = 1970;
        this->hour = 0;
        this->minutes = 0;
        this->seconds = 0;
    }
}

std::string DateTime::toString() const {
    std::ostringstream oss;
    oss << day << ". " << month << ". " << year << " ";
    if (hour < 10) oss << "0";
    oss << hour << ":";
    if (minutes < 10) oss << "0";
    oss << minutes << ":";
    if (seconds < 10) oss << "0";
    oss << seconds << " UTC";

    if (timeZone >= 0)
        oss << "+" << timeZone;
    else
        oss << timeZone;

    return oss.str();
}

bool DateTime::isValid(unsigned int day, unsigned int month, unsigned int year,
                       unsigned int hours, unsigned int minutes, unsigned int seconds) {
    if (year < 1970 || month < 1 || month > 12 || day < 1 || hours > 23 || minutes > 59 || seconds > 59)
        return false;

    static const unsigned int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    return day <= daysInMonth[month - 1];
}

int DateTime::getTimeZone() {
    return timeZone;
}

void DateTime::setTimeZone(int tz) {
    if (tz >= -12 && tz <= 14) {
        timeZone = tz;
    }
}

// Implementirana kao statička funkcija na nivou fajla
static long julianDay(unsigned int day, unsigned int month, unsigned int year) {
    if (month <= 2) {
        year -= 1;
        month += 12;
    }
    long A = year / 100;
    long B = 2 - A + A / 4;
    return static_cast<long>(365.25 * (year + 4716)) +
           static_cast<long>(30.6001 * (month + 1)) +
           day + B - 1524;
}

int DateTime::daysBetween(const DateTime& dt1, const DateTime& dt2) {
    long jd1 = julianDay(dt1.day, dt1.month, dt1.year);
    long jd2 = julianDay(dt2.day, dt2.month, dt2.year);
    return std::abs(static_cast<int>(jd1 - jd2));
}
