#ifndef THERMOMETER_H
#define THERMOMETER_H

#include <string>
#include "TemperatureUnit.h"
#include "Manufacturer.h"

class Thermometer {
protected:
    std::string id;
    int minRange;
    int maxRange;
    Manufacturer manufacturer;
    TemperatureUnit unit;

public:
    Thermometer(std::string id, int minRange, int maxRange,
                Manufacturer manufacturer, TemperatureUnit unit);

    virtual ~Thermometer() = default;

    std::string getId() const;
    int getMinRange() const;
    int getMaxRange() const;
    TemperatureUnit getUnit() const;

    virtual std::string toString() const;
};

#endif
