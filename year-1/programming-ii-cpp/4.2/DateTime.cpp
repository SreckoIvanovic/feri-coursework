#include "DateTime.h"
#include <ctime>
#include <sstream>

DateTime::DateTime()
    : m_day(1), m_month(1), m_year(2000),
      m_hour(0), m_minute(0), m_second(0)
{
}

DateTime::DateTime(unsigned int day,
                   unsigned int month,
                   unsigned int year,
                   unsigned int hour,
                   unsigned int minute,
                   unsigned int second)
    : m_day(day), m_month(month), m_year(year),
      m_hour(hour), m_minute(minute), m_second(second)
{
}

// Get i Set metode
unsigned int DateTime::getDay() const { return m_day; }
void DateTime::setDay(unsigned int day) { m_day = day; }

unsigned int DateTime::getMonth() const { return m_month; }
void DateTime::setMonth(unsigned int month) { m_month = month; }

unsigned int DateTime::getYear() const { return m_year; }
void DateTime::setYear(unsigned int year) { m_year = year; }

unsigned int DateTime::getHour() const { return m_hour; }
void DateTime::setHour(unsigned int hour) { m_hour = hour; }

unsigned int DateTime::getMinute() const { return m_minute; }
void DateTime::setMinute(unsigned int minute) { m_minute = minute; }

unsigned int DateTime::getSecond() const { return m_second; }
void DateTime::setSecond(unsigned int second) { m_second = second; }

// Metoda za dobijanje trenutnog datuma/vremena
DateTime DateTime::getCurrentDateTime()
{
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);

    return DateTime(
        localTime->tm_mday,
        localTime->tm_mon + 1,       // mjeseci se računaju od 0
        localTime->tm_year + 1900,   // godine počinju od 1900
        localTime->tm_hour,
        localTime->tm_min,
        localTime->tm_sec
    );
}

// toString metoda – format DD.MM.YYYY HH:MM:SS
std::string DateTime::toString() const
{
    std::ostringstream oss;
    oss << (m_day < 10 ? "0" : "") << m_day << "."
        << (m_month < 10 ? "0" : "") << m_month << "."
        << m_year << " "
        << (m_hour < 10 ? "0" : "") << m_hour << ":"
        << (m_minute < 10 ? "0" : "") << m_minute << ":"
        << (m_second < 10 ? "0" : "") << m_second;
    return oss.str();
}