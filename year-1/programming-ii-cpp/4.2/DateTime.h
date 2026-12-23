#ifndef DATE_TIME_H
#define DATE_TIME_H
#include <string>

class DateTime
{
private:
    unsigned int m_day;
    unsigned int m_month;
    unsigned int m_year;
    unsigned int m_hour;
    unsigned int m_minute;
    unsigned int m_second;

public:
    // Konstruktor bez parametara
    DateTime();

    // Konstruktor sa parametrima
    DateTime(unsigned int day,
             unsigned int month,
             unsigned int year,
             unsigned int hour,
             unsigned int minute,
             unsigned int second);

    // Get/Set metode
    unsigned int getDay() const;
    void setDay(unsigned int day);

    unsigned int getMonth() const;
    void setMonth(unsigned int month);

    unsigned int getYear() const;
    void setYear(unsigned int year);

    unsigned int getHour() const;
    void setHour(unsigned int hour);

    unsigned int getMinute() const;
    void setMinute(unsigned int minute);

    unsigned int getSecond() const;
    void setSecond(unsigned int second);

    // Metoda za dobijanje trenutnog sistema datuma/vremena
    static DateTime getCurrentDateTime();

    // toString metoda
    std::string toString() const;
};
#endif