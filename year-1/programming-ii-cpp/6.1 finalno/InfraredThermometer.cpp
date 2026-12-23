#include "InfraredThermometer.h"
#include <sstream>
#include <cstdlib> // za generisanje vrednosti

// Konstruktor - postavlja sve parametre infracrvenog termometra
InfraredThermometer::InfraredThermometer(std::string name, float minRange, float maxRange,
                                         Manufacturer *manufacturer, TemperatureUnit unit, float responseTime)
    : Thermometer(name, minRange, maxRange, manufacturer, unit), responseTime(responseTime)
{
}

// Destruktor - ovde nije potrebna dodatna logika
InfraredThermometer::~InfraredThermometer() {}

// Postavlja vreme odziva
void InfraredThermometer::setResponseTime(float responseTime)
{
    this->responseTime = responseTime;
}

// Vraca vreme odziva
float InfraredThermometer::getResponseTime() const
{
    return responseTime;
}

// Generise novu mernu vrednost unutar opsega
Measurement InfraredThermometer::getMeasurement() const
{
    float value = minRange + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (maxRange - minRange)));
    DateTime dt = DateTime::getCurrentDateTime();
    return Measurement(value, dt);
}

// Vraca informacije o uredjaju kao string
std::string InfraredThermometer::toString() const
{
    std::stringstream ss;
    ss << "InfraredThermometer: " << name
       << ", Range: [" << minRange << ", " << maxRange << "] "
       << temperatureUnitToString(getUnit())
       << ", Response Time: " << responseTime << " s, Manufacturer: " << manufacturer->toString();
    return ss.str();
}