#include "DigitalThermometer.h"
#include <sstream>

// Konstruktor koji inicijalizuje digitalni termometar sa zadatim parametrima
DigitalThermometer::DigitalThermometer(const std::string& name, float minRange, float maxRange,
                                     Manufacturer* manufacturer, TemperatureUnit unit,
                                     float deviation)
    : Thermometer(name, minRange, maxRange, manufacturer, unit),
      deviation(deviation) {}

// Vraca vrednost devijacije
float DigitalThermometer::getDeviation() const {
    return deviation;
}

// Postavlja novu vrednost devijacije
void DigitalThermometer::setDeviation(float deviation) {
    this->deviation = deviation;
}

// Vraca string sa podacima o digitalnom termometru
std::string DigitalThermometer::toString() const {
    std::ostringstream oss;
    oss << "DigitalThermometer: " << name
        << " [Range: " << minRange << " - " << maxRange << "] "
        << "Unit: " << Thermometer::temperatureUnitToString(unit)
        << ", Deviation: " << deviation
        << ", Manufacturer: " << manufacturer->getName();
    return oss.str();
}