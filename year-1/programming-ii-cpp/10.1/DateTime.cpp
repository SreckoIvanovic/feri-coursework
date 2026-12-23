#include "DateTime.h"
#include <sstream>
#include <iomanip>

// Konstruktor koji postavlja sve vrednosti datuma i vremena
DateTime::DateTime(unsigned int d, unsigned int m, unsigned int y,
                   unsigned int h, unsigned int min, unsigned int s)
    : day(d), month(m), year(y), hour(h), minutes(min), seconds(s) {}

// Metoda koja pretvara datum i vreme u tekstualni format sa nulama ispred brojeva
std::string DateTime::toString() const {
    std::ostringstream oss;
    // Ispis dana sa vodecom nulom ako je jednocifren
    oss << std::setw(2) << std::setfill('0') << day << ". "
        // Ispis meseca sa vodecom nulom
        << std::setw(2) << std::setfill('0') << month << ". "
        << year << " "
        // Ispis sata sa vodecom nulom
        << std::setw(2) << std::setfill('0') << hour << ":"
        // Ispis minuta sa vodecom nulom
        << std::setw(2) << std::setfill('0') << minutes << ":"
        // Ispis sekundi sa vodecom nulom
        << std::setw(2) << std::setfill('0') << seconds;
    return oss.str();
}