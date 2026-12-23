#include "DateTime.h"
#include <sstream>
#include <iomanip>

// Konstruktor koji postavlja sve vrednosti datuma i vremena
DateTime::DateTime(unsigned int d, unsigned int m, unsigned int y,
                   unsigned int h, unsigned int min, unsigned int s)
    : day(d), month(m), year(y), hour(h), minutes(min), seconds(s) {
    // Proveravamo osnovne granice
    if (d < 1 || d > 31 || m < 1 || m > 12 || h > 23 || min > 59 || s > 59) {
        throw InvalidDateTimeException("Neveljaven datum ali ura.");
    }

    // Februar maksimalno 29 dana (bez obzira na prestupnu godinu)
    if (m == 2 && d > 29) {
        throw InvalidDateTimeException("Februar ne more imeti vec kot 29 dni.");
    }

    // Mjeseci sa 30 dana
    if ((m == 4 || m == 6 || m == 9 || m == 11) && d > 30) {
        throw InvalidDateTimeException("Ta mesec ima samo 30 dni.");
    }
}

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