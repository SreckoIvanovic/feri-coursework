#include "DateTime.h"
#include <iostream>

using namespace std;

// Staticki clan koji definise vremensku zonu (UTC pomeraj)
int DateTime::timeZone = 1;

// Funkcija proverava da li su uneti datum i vreme validni
bool DateTime::isValidDateTime(unsigned int day, unsigned int month, unsigned int year,
                               unsigned int hour, unsigned int minutes, unsigned int seconds)
{
    // Provera da li su mesec, dan i godina u prihvatljivom opsegu
    if (year < 1970 || month < 1 || month > 12 || day < 1 || day > 31)
    {
        return false;
    }

    // Broj dana po mesecima (osnovno)
    unsigned int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Provera prestupne godine i azuriranje februara
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
    {
        daysInMonth[1] = 29;
    }

    // Ako dan prelazi broj dana u datom mesecu, nije validan
    if (day > daysInMonth[month - 1])
    {
        return false;
    }

    // Provera da li su vrednosti za sat, minut i sekunde validne
    if (hour > 23 || minutes > 59 || seconds > 59)
    {
        return false;
    }

    return true;
}

// Konstruktor koji postavlja vrednosti ako su validne, u suprotnom postavlja podrazumevane
DateTime::DateTime(unsigned int day, unsigned int month, unsigned int year,
                   unsigned int hour, unsigned int minutes, unsigned int seconds)
{
    if (isValidDateTime(day, month, year, hour, minutes, seconds))
    {
        this->day = day;
        this->month = month;
        this->year = year;
        this->hour = hour;
        this->minutes = minutes;
        this->seconds = seconds;
    }
    else
    {
        // Ako su vrednosti nevalidne, postavlja se pocetni datum i vreme
        this->day = 1;
        this->month = 1;
        this->year = 1970;
        this->hour = 0;
        this->minutes = 0;
        this->seconds = 0;
    }
}

// Staticka funkcija koja vraca trenutni datum i vreme sistema
DateTime DateTime::getCurrentDateTime()
{
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm *localTime = std::localtime(&currentTime);

    // Kreira objekat DateTime sa vrednostima iz sistema
    return {static_cast<unsigned int>(localTime->tm_mday), static_cast<unsigned int>(localTime->tm_mon + 1), static_cast<unsigned int>(localTime->tm_year + 1900),
            static_cast<unsigned int>(localTime->tm_hour), static_cast<unsigned int>(localTime->tm_min), static_cast<unsigned int>(localTime->tm_sec)};
}

// Vraca datum i vreme kao formatiran string
string DateTime::toString() const
{
    ostringstream timeFormat;
    timeFormat << day << ". " << month << ". " << year << " "
               << setw(2) << setfill('0') << hour << ":"
               << setw(2) << setfill('0') << minutes << ":"
               << setw(2) << setfill('0') << seconds
               << " UTC" << (timeZone >= 0 ? "+" : "") << timeZone;
    return timeFormat.str();
}

// Wrapper funkcija koja poziva proveru validnosti
bool DateTime::isValid(unsigned int day, unsigned int month, unsigned int year,
                       unsigned int hour, unsigned int minutes, unsigned int seconds)
{
    return isValidDateTime(day, month, year, hour, minutes, seconds);
}

// Vraca trenutno podesenu vremensku zonu
int DateTime::getTimeZone()
{
    return timeZone;
}

// Postavlja novu vremensku zonu ako je u opsegu
void DateTime::setTimeZone(int newTimeZone)
{
    if (newTimeZone >= -12 && newTimeZone <= 14)
    {
        timeZone = newTimeZone;
    }
    else
    {
        cout << "Neveljaven casovni pas. Vrednost ostaja nespremenjena." << endl;
    }
}

// Funkcija koja parsira string formata DD.MM.YYYY i vraca DateTime objekat
DateTime DateTime::parse(string date)
{
    unsigned int day, month, year;
    char dot1, dot2;

    istringstream formatDate(date);
    formatDate >> day >> dot1 >> month >> dot2 >> year;

    // Provera formata i ispis poruke ako nije validan
    if (!(formatDate) || dot1 != '.' || dot2 != '.')
    {
        cout << "Neveljaven format datuma: !!(DD.MM.YYYY)!!" << date << endl;
        return DateTime(1, 1, 1970, 0, 0, 0);
    }

    return DateTime(day, month, year, 0, 0, 0);
}