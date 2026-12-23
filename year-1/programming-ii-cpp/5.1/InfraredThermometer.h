#ifndef INFRAREDTHERMOMETER_H
#define INFRAREDTHERMOMETER_H

#include "Thermometer.h"

// Klasa koja predstavlja infracrveni termometar, nasledjuje klasu Thermometer
class InfraredThermometer : public Thermometer {
private:
    float responseTime; // Vreme odziva termometra u milisekundama

public:
    // Konstruktor koji inicijalizuje infracrveni termometar sa zadatim parametrima
    InfraredThermometer(const std::string& name, float minRange, float maxRange,
                        Manufacturer* manufacturer, TemperatureUnit unit,
                        float responseTime);

    // Vraca vreme odziva termometra
    float getResponseTime() const;

    // Postavlja novo vreme odziva termometra
    void setResponseTime(float responseTime);

    // Vraca string sa podacima o infracrvenom termometru
    std::string toString() const override;
};

#endif