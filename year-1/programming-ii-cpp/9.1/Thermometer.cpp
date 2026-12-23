#include "Thermometer.h"

Thermometer::Thermometer(std::string id, int minRange, int maxRange,
                         Manufacturer manufacturer, TemperatureUnit unit)
    : id(id), minRange(minRange), maxRange(maxRange),
      manufacturer(manufacturer), unit(unit) {}

std::string Thermometer::getId() const {
    return id;
}

int Thermometer::getMinRange() const {
    return minRange;
}

int Thermometer::getMaxRange() const {
    return maxRange;
}

TemperatureUnit Thermometer::getUnit() const {
    return unit;
}

std::string Thermometer::toString() const {
    return "Thermometer: " + id + " [" + std::to_string(minRange) + ", " +
           std::to_string(maxRange) + "] " + manufacturer.toString();
}
