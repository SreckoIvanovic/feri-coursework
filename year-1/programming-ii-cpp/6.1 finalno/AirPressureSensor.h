#ifndef AIRPRESSURESENSOR_H
#define AIRPRESSURESENSOR_H

#include "Sensor.h"

class AirPressureSensor : public Sensor {
public:
    AirPressureSensor(std::string name, float minRange, float maxRange, 
                     Manufacturer* manufacturer);
    
    Measurement getMeasurement() const override;
    std::string toString() const override;
};

#endif