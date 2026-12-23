#ifndef DIGITALTHERMOMETER_H
#define DIGITALTHERMOMETER_H

#include "Thermometer.h"

class DigitalThermometer : public Thermometer {
private:
    float deviation; // Instancna promjenljiva

public:
    // Konstruktor sa svim parametrima
    DigitalThermometer(const std::string& name, float minRange, float maxRange,
                      Manufacturer* manufacturer, TemperatureUnit unit,
                      float deviation);

    // Get metoda za deviation
    float getDeviation() const;

    // Set metoda za deviation
    void setDeviation(float deviation);

    // Override metoda toString()
    std::string toString() const override;
};

#endif