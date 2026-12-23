#ifndef THERMOMETER_H
#define THERMOMETER_H

#include <string>
#include "Manufacturer.h"
#include "TemperatureUnit.h"
#include "Measurement.h"

// Klasa koja predstavlja osnovni model termometra
class Thermometer {
protected:
    std::string name;        // Naziv termometra
    float minRange;          // Minimalni opseg merenja
    float maxRange;          // Maksimalni opseg merenja
    Manufacturer* manufacturer; // Proizvodjac termometra
    TemperatureUnit unit;    // Mjerna jedinica temperature

public:
    // Konstruktor koji inicijalizuje termometar sa zadatim vrednostima
    Thermometer(const std::string& name, float minRange, float maxRange,
                Manufacturer* manufacturer, TemperatureUnit unit);

    // Virtualni destruktor
    virtual ~Thermometer() = default;

    // Funkcije za dobijanje vrednosti atributa
    std::string getName() const;
    float getMinRange() const;
    float getMaxRange() const;
    Manufacturer* getManufacturer() const;
    TemperatureUnit getUnit() const;

    // Funkcije za postavljanje vrednosti atributa
    void setName(const std::string& name);
    void setMinRange(float minRange);
    void setMaxRange(float maxRange);
    void setManufacturer(Manufacturer* manufacturer);
    void setUnit(TemperatureUnit unit);

    // Virtualna funkcija koja simulira merenje temperature
    Measurement getMeasurement() const;

    // Pomocna funkcija koja konvertuje jedinicu temperature u string
    static std::string temperatureUnitToString(TemperatureUnit unit);

    // Virtualna funkcija koja vraca string reprezentaciju termometra
    virtual std::string toString() const;
};

#endif
