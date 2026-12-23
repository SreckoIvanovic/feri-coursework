#include "DigitalThermometer.h"

DigitalThermometer::DigitalThermometer(std::string id, int minRange, int maxRange,
                                       Manufacturer manufacturer, TemperatureUnit unit)
    : Thermometer(id, minRange, maxRange, manufacturer, unit) {}

std::string DigitalThermometer::toString() const {
    return "DigitalThermometer: " + id + " [" + std::to_string(minRange) + ", " +
           std::to_string(maxRange) + "] " + manufacturer.toString();
}
