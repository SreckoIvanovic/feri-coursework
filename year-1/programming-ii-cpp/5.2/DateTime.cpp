#include "DateTime.h"
#include <chrono>
#include <ctime>
#include <sstream>
#include <cmath>

// Konstruktor (inicijalizira timeZone na 1)
DateTime::DateTime(unsigned int day, unsigned int month, unsigned int year,
                   unsigned int hour, unsigned int minutes, unsigned int seconds)
    : day(1), month(1), year(1970), hour(0), minutes(0), seconds(0) {
    if (isValid(day, month, year, hour, minutes, seconds)) {
        this->day = day;
        this->month = month;
        this->year = year;
        this->hour = hour;
        this->minutes = minutes;
        this->seconds = seconds;
    }
}

DateTime DateTime::getCurrentTime() {
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm* localTime = std::localtime(&currentTime);

    return DateTime(
        localTime->tm_mday,
        localTime->tm_mon + 1,
        localTime->tm_year + 1900,
        localTime->tm_hour,
        localTime->tm_min,
        localTime->tm_sec
    );
}

unsigned int DateTime::getDay() const {
    return day; // Vraća dan iz objekta DateTime
}
// Validacija datuma (uključujući prijestupne godine)
bool DateTime::isValid(unsigned int day, unsigned int month, unsigned int year,
                       unsigned int hours, unsigned int minutes, unsigned int seconds) {
    if (year < 1970 || month < 1 || month > 12 || day < 1 || hours > 23 || minutes > 59 || seconds > 59) {
        return false;
    }

    static const unsigned int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    unsigned int maxDays = daysInMonth[month - 1];

    // Provjera za februar i prijestupnu godinu
    if (month == 2) {
        bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        maxDays = isLeapYear ? 29 : 28;
    }

    return day <= maxDays;
}

// Razlika u danima (Julijanski dani)
int DateTime::getDifferenceDays(const DateTime& d1, const DateTime& d2) {
    auto toJulian = [](unsigned int y, unsigned int m, unsigned int d) {
        return (1461 * (y + 4800 + (m - 14)/12))/4
             + (367 * (m - 2 - 12 * ((m - 14)/12)))/12
             - (3 * ((y + 4900 + (m - 14)/12)/100))/4
             + d - 32075;
    };

    int julian1 = toJulian(d1.year, d1.month, d1.day);
    int julian2 = toJulian(d2.year, d2.month, d2.day);
    return std::abs(julian2 - julian1);
}

// Getter i setter za vremensku zonu
int DateTime::timeZone = 1; // Inicijalizacija statičke varijable

void DateTime::setTimeZone(int tz) {
    if (tz >= -12 && tz <= 14) {
        timeZone = tz;
    }
}

// Pretvorba u string
std::string DateTime::toString() const {
    std::ostringstream oss;
    oss << day << "." << month << "." << year << " "
        << (hour < 10 ? "0" : "") << hour << ":"
        << (minutes < 10 ? "0" : "") << minutes << ":"
        << (seconds < 10 ? "0" : "") << seconds
        << " UTC" << (timeZone >= 0 ? "+" : "") << timeZone;
    return oss.str();
}