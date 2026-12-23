#ifndef INFRAREDTHERMOMETER_H
#define INFRAREDTHERMOMETER_H

#include "Thermometer.h"

// Klasa koja predstavlja infracrveni termometar
class InfraredThermometer : public Thermometer
{
private:
    float responseTime; // Vreme odziva u sekundama

public:
    // Konstruktor koji postavlja sve atribute termometra
    InfraredThermometer(std::string name, float minRange, float maxRange,
                        Manufacturer *manufacturer, TemperatureUnit unit, float responseTime);

    // Virtualni destruktor
    virtual ~InfraredThermometer();

    // Postavlja vreme odziva
    void setResponseTime(float responseTime);

    // Vraca vreme odziva
    float getResponseTime() const;

    // Generise merenje temperature
    Measurement getMeasurement() const override;

    // Vraca opis termometra kao string
    std::string toString() const override;
};

#endif