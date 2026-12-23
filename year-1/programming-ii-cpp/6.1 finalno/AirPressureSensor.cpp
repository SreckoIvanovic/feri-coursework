#include "AirPressureSensor.h"
#include <cstdlib>
#include <sstream>
#include <iomanip>

AirPressureSensor::AirPressureSensor(std::string name, float minRange, float maxRange,
                                   Manufacturer* manufacturer)
    : Sensor(name, minRange, maxRange, manufacturer) {}

Measurement AirPressureSensor::getMeasurement() const {
    float value = minRange + static_cast<float>(rand()) / 
                 (static_cast<float>(RAND_MAX/(maxRange - minRange)));
    DateTime dt = DateTime::getCurrentDateTime();
    return Measurement(value, dt);
}

std::string AirPressureSensor::toString() const {
    std::ostringstream oss;
    oss << "Name: " << name 
        << ", range: " << std::fixed << std::setprecision(2) << minRange << " - " << maxRange
        << ", manufacturer: " << manufacturer->toString()
        << ", value: " << getMeasurement().getValue()
        << ", dateTime: " << DateTime::getCurrentDateTime().toString()
        << ", unit: kPa";
    return oss.str();
}