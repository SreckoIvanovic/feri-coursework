#ifndef THERMOMETER_H
#define THERMOMETER_H

#include <string>
#include "Manufacturer.h"
#include "TemperatureUnit.h"
#include "Measurement.h"

class Thermometer {
private:
    std::string name;
    float minRange;
    float maxRange;
    Manufacturer* manufacturer;
    TemperatureUnit unit;
    unsigned int weight;

public:
    Thermometer(const std::string& name, float minRange, float maxRange,
                Manufacturer* manufacturer, TemperatureUnit unit, unsigned int weight = 0);

    std::string getName() const;
    float getMinRange() const;
    float getMaxRange() const;
    Manufacturer* getManufacturer() const;
    TemperatureUnit getUnit() const;
    unsigned int getWeight() const;

    void setName(const std::string& name);
    void setMinRange(float minRange);
    void setMaxRange(float maxRange);
    void setManufacturer(Manufacturer* manufacturer);
    void setUnit(TemperatureUnit unit);
    void setWeight(unsigned int weight);

    Measurement getMeasurement() const;
    static std::string temperatureUnitToString(TemperatureUnit unit);
    std::string toString() const;
};

#endif