#ifndef THERMOMETER_H
#define THERMOMETER_H
#include <string>
#include "Manufacturer.h"
#include "Range.h"
#include "TemperatureUnit.h"
#include "Measurement.h"
class Thermometer
{
private:
    std::string m_name;
    Manufacturer m_manufacturer;  // Može biti i pokazivač, ako tako zahtjeva UML
    Range m_range;
    TemperatureUnit m_unit;

public:
    // Konstruktor
    Thermometer(const std::string& name,
                const Manufacturer& manufacturer,
                const Range& range,
                TemperatureUnit unit);

    // Get/Set metode
    std::string getName() const;
    void setName(const std::string& name);

    Manufacturer getManufacturer() const;
    void setManufacturer(const Manufacturer& manufacturer);

    Range getRange() const;
    void setRange(const Range& range);

    TemperatureUnit getUnit() const;
    void setUnit(TemperatureUnit unit);
    Measurement getMeasurement() const;
    // toString metoda – UML specificira da prima TemperatureUnit kao parametar
    std::string toString(TemperatureUnit unit) const;
};
#endif