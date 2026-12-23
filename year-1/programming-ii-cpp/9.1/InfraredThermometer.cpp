#include "InfraredThermometer.h"

InfraredThermometer::InfraredThermometer(std::string id, int minRange, int maxRange,
                                         Manufacturer manufacturer, TemperatureUnit unit, int distance)
    : Thermometer(id, minRange, maxRange, manufacturer, unit), distance(distance) {}

std::string InfraredThermometer::toString() const {
    return "InfraredThermometer: " + id + " [" + std::to_string(minRange) + ", " +
           std::to_string(maxRange) + "] distance=" + std::to_string(distance) +
           " " + manufacturer.toString();
}
