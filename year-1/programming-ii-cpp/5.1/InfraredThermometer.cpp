#include "InfraredThermometer.h"
#include <sstream>

// Konstruktor koji inicijalizuje infracrveni termometar sa zadatim parametrima
InfraredThermometer::InfraredThermometer(const std::string& name, float minRange, float maxRange,
                                         Manufacturer* manufacturer, TemperatureUnit unit,
                                         float responseTime)
    : Thermometer(name, minRange, maxRange, manufacturer, unit),
      responseTime(responseTime) {}

// Funkcija koja vraca vreme odziva termometra
float InfraredThermometer::getResponseTime() const { return responseTime; }

// Funkcija koja postavlja novo vreme odziva termometra
void InfraredThermometer::setResponseTime(float rt) { responseTime = rt; }

// Funkcija koja vraca string sa podacima o infracrvenom termometru
std::string InfraredThermometer::toString() const {
    std::ostringstream oss;
    oss << "InfraredThermometer: " << name
        << " [Range: " << minRange << " - " << maxRange << "] "
        << "Unit: " << Thermometer::temperatureUnitToString(unit)
        << ", Response Time: " << responseTime << "ms"
        << ", Manufacturer: " << manufacturer->getName();
    return oss.str();
}
