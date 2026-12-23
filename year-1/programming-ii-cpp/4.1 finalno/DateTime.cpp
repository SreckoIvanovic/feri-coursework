#include "DateTime.h"
#include <chrono>
#include <ctime>
#include <sstream>

// Inicijalizacija staticke promenljive za vremensku zonu
int DateTime::timeZone = 1;

// Konstruktor klase DateTime
DateTime::DateTime(unsigned int day, unsigned int month, unsigned int year,
                   unsigned int hour, unsigned int minutes, unsigned int seconds) {
    if (isValid(day, month, year, hour, minutes, seconds)) {
        // Ako su podaci ispravni, postavljaju se vrednosti
        this->day = day;
        this->month = month;
        this->year = year;
        this->hour = hour;
        this->minutes = minutes;
        this->seconds = seconds;
    } else {
        // Ako su podaci neispravni, postavljaju se podrazumevane vrednosti
        this->day = 1;
        this->month = 1;
        this->year = 1970;
        this->hour = 0;
        this->minutes = 0;
        this->seconds = 0;
    }
}

DateTime DateTime::getCurrentDateTime() {
    auto now = std::chrono::system_clock::now(); // Dobija trenutno vreme sistema
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now); // Konvertuje ga u time_t format
    std::tm* localTime = std::localtime(&currentTime); // Konvertuje u lokalno vreme

    // Kreira i vraca objekat DateTime sa trenutnim podacima
    return {static_cast<unsigned int>(localTime->tm_mday),
            static_cast<unsigned int>(localTime->tm_mon + 1),
            static_cast<unsigned int>(localTime->tm_year + 1900),
            static_cast<unsigned int>(localTime->tm_hour),
            static_cast<unsigned int>(localTime->tm_min),
            static_cast<unsigned int>(localTime->tm_sec)};
}

bool DateTime::isValid(unsigned int day, unsigned int month, unsigned int year,
                       unsigned int hours, unsigned int minutes, unsigned int seconds) {
    // Provera granica za godine, mesece, dane i vreme
    if (year < 1970 || month < 1 || month > 12 || day < 1 || hours > 23 || minutes > 59 || seconds > 59)
        return false;

    // Staticki niz koji cuva broj dana u svakom mesecu
    static const unsigned int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // Provera da li je dan u dozvoljenom opsegu za dati mesec
    return day <= daysInMonth[month - 1];
}

int DateTime::getTimeZone() { return timeZone; }

// Metoda za postavljanje vremenske zone
void DateTime::setTimeZone(int tz) {
    if (tz >= -12 && tz <= 14) // (dozvoljene vrednosti od -12 do +14)
        timeZone = tz;
}

// Konvertuje datum i vreme u string format
std::string DateTime::toString() const {
    std::ostringstream oss; // Objekat za formiranje stringa

    // Dodaje datum u format dan mjesec godina
    oss << day << "." << month << "." << year << " ";

    // Formatira sate, minute i sekunde tako da uvek imaju dve cifre
    if (hour < 10) oss << "0"; oss << hour << ":";
    if (minutes < 10) oss << "0"; oss << minutes << ":";
    if (seconds < 10) oss << "0"; oss << seconds;

    oss << " UTC" << (timeZone >= 0 ? "+" : "") << timeZone;

    return oss.str(); // Vraca formatiran string
}
