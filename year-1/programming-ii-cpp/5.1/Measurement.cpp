#include "Measurement.h"
#include <sstream>

// Konstruktor klase Measurement
Measurement::Measurement(float value, const DateTime& dateTime)
    : value(value), dateTime(dateTime) {}

// Vraca izmjerenu vrednost
float Measurement::getValue() const { return value; }

// Vraca datum i vreme kada je vrednost izmjerena.
DateTime Measurement::getDateTime() const { return dateTime; }

// Vraca izmjerenu vrednost u tekstualnom formatu
std::string Measurement::toString() const {
    std::ostringstream oss;
    oss << value << " (" << dateTime.toString() << ")";
    return oss.str();
}