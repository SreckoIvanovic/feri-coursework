#include "Thermometer.h"
#include <cstdlib>
#include <sstream>

Thermometer::Thermometer(const std::string& name, float min, float max,
                         Manufacturer* manufacturer, TemperatureUnit unit, unsigned int weight)
    : name(name), minRange(min), maxRange(max),
      manufacturer(manufacturer), unit(unit), weight(weight) {}

// Get metode
std::string Thermometer::getName() const { return name; }
float Thermometer::getMinRange() const { return minRange; }
float Thermometer::getMaxRange() const { return maxRange; }
Manufacturer* Thermometer::getManufacturer() const { return manufacturer; }
TemperatureUnit Thermometer::getUnit() const { return unit; }
unsigned int Thermometer::getWeight() const { return weight; }

// Set metode
void Thermometer::setName(const std::string& name) { this->name = name; }
void Thermometer::setMinRange(float minRange) { this->minRange = minRange; }
void Thermometer::setMaxRange(float maxRange) { this->maxRange = maxRange; }
void Thermometer::setManufacturer(Manufacturer* manufacturer) { this->manufacturer = manufacturer; }
void Thermometer::setUnit(TemperatureUnit unit) { this->unit = unit; }
void Thermometer::setWeight(unsigned int weight) { this->weight = weight; }

// Ostale metode
Measurement Thermometer::getMeasurement() const {
    float random = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
    float value = minRange + random * (maxRange - minRange);
    DateTime current = DateTime::getCurrentDateTime();
    return Measurement(value, current);
}

std::string Thermometer::temperatureUnitToString(TemperatureUnit unit) {
    switch(unit) {
        case TemperatureUnit::Celsius: return "Celsius";
        case TemperatureUnit::Fahrenheit: return "Fahrenheit";
        case TemperatureUnit::Kelvin: return "Kelvin";
        default: return "Unknown";
    }
}

std::string Thermometer::toString() const {
    std::ostringstream oss;
    oss << "Thermometer: " << name
        << " [Range: " << minRange << " - " << maxRange << "] "
        << "Unit: " << temperatureUnitToString(unit)
        << ", Weight: " << weight << "g"
        << ", Manufacturer: " << manufacturer->getName();
    return oss.str();
}