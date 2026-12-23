#ifndef DIGITALTHERMOMETER_H
#define DIGITALTHERMOMETER_H

#include "Thermometer.h"

class DigitalThermometer : public Thermometer {
public:
    DigitalThermometer(std::string id, int minRange, int maxRange,
                       Manufacturer manufacturer, TemperatureUnit unit);

    std::string toString() const override;
};

#endif
