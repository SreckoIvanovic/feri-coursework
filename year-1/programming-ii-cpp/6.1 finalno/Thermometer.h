#ifndef THERMOMETER_H
#define THERMOMETER_H

#include <string>
#include "Sensor.h"
#include "Manufacturer.h"
#include "Measurement.h"

#pragma once

// Enumeracija koja predstavlja jedinice temperature
enum class TemperatureUnit
{
    Celsius,    // Celzijus
    Fahrenheit, // Farenhajt
    Kelvin      // Kelvin
};

// Klasa Thermometer koja nasleđuje klasu Sensor
class Thermometer : public Sensor
{
private:
    TemperatureUnit unit; // Jedinica temperature
    bool isEnabled; // Status da li je termometar omogucen

public:
    // Konstruktor koji postavlja ime, opseg, proizvodjaca i jedinicu temperature
    Thermometer(string name, float minRange, float maxRange, Manufacturer *manufacturer, TemperatureUnit unit);
    // Destruktor
    virtual ~Thermometer();

    // Vraca da li je termometar omogucen
    bool getIsEnabled() const;
    // Postavlja da li je termometar omogucen
    void setIsEnabled(bool isEnabled);


    // Vraca jedinicu temperature
    TemperatureUnit getUnit() const;
    // Postavlja jedinicu temperature
    void setUnit(TemperatureUnit unit);

    // Vraca merenje temperature
    Measurement getMeasurement() const override;

    // Pretvara jedinicu temperature u string
    static string temperatureUnitToString(TemperatureUnit unit);

    // Vraca formatirani string sa informacijama o termometru
    virtual string toString() const override;
};

#endif
