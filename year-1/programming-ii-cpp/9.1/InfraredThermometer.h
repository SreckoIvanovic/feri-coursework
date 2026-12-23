#ifndef INFRAREDTHERMOMETER_H
#define INFRAREDTHERMOMETER_H

#include "Thermometer.h"

class InfraredThermometer : public Thermometer {
private:
    int distance;

public:
    InfraredThermometer(std::string id, int minRange, int maxRange,
                        Manufacturer manufacturer, TemperatureUnit unit, int distance);

    std::string toString() const override;
};

#endif
