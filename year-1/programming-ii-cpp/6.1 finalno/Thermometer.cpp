#include "Thermometer.h"
#include <sstream>
#include <cstdlib>

// Konstruktor - postavlja ime, opseg, proizvodjaca i jedinicu merenja
Thermometer::Thermometer(string name, float minRange, float maxRange, Manufacturer *manufacturer, TemperatureUnit unit)
    : Sensor(name, minRange, maxRange, manufacturer), unit(unit), isEnabled(true)
{
}

// Destruktor
Thermometer::~Thermometer() {}

// Vraca da li je termometar omogucen
bool Thermometer::getIsEnabled() const
{
    return isEnabled;
}

// Postavlja da li je termometar omogucen
void Thermometer::setIsEnabled(bool isEnabled)
{
    this->isEnabled = isEnabled;
}

// Vraca jedinicu temperature
TemperatureUnit Thermometer::getUnit() const
{
    return unit;
}

// Postavlja jedinicu temperature
void Thermometer::setUnit(TemperatureUnit unit)
{
    this->unit = unit;
}

// Vraca merenje temperature u slucajnom opsegu
Measurement Thermometer::getMeasurement() const
{
    // Random generacija vrednosti unutar opsega
    float value = minRange + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (maxRange - minRange)));
    DateTime dt = DateTime::getCurrentDateTime();
    return Measurement(value, dt);
}

// Pretvara jedinicu temperature u string
string Thermometer::temperatureUnitToString(TemperatureUnit unit)
{
    switch (unit)
    {
    case TemperatureUnit::Celsius:
        return "Celsius";
    case TemperatureUnit::Fahrenheit:
        return "Fahrenheit";
    case TemperatureUnit::Kelvin:
        return "Kelvin";
    default:
        return "Unknown";
    }
}

// Vraca formatirani string sa informacijama o termometru
string Thermometer::toString() const
{
    stringstream ss;
    ss << "Thermometer: " << name
       << ", Range: [" << minRange << ", " << maxRange << "] "
       <<temperatureUnitToString(getUnit())
       << ", Manufacturer: " << manufacturer->toString();
    return ss.str();
}