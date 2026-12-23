#include "Measurement.h"
#include <sstream>

// Konstruktor - postavlja vrednost i datum-vreme merenja
Measurement::Measurement(float value, DateTime dateTime)
    : value(value), dateTime(dateTime) {}

// Vraca vrednost merenja
float Measurement::getValue() const
{
    return this->value;
}

// Vraca merenje kao formatiran string
std::string Measurement::toString() const
{
    std::ostringstream oss;
    oss << "Measurement: " << value << " at " << dateTime.toString();
    return oss.str();
}