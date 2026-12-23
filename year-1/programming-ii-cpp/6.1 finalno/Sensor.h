#ifndef SENSOR_H
#define SENSOR_H

#include <string>
#include "Measurement.h"
#include "Manufacturer.h"

// Apstraktna klasa koja predstavlja senzor
// Osnovna klasa koja ne može da se koristi samostalno, već se nasleđuje
class Sensor
{
protected:
    std::string name;      // Ime senzora
    float minRange;        // Minimalni opseg merenja
    float maxRange;        // Maksimalni opseg merenja
    Manufacturer *manufacturer; // Pokazivac na proizvodjaca senzora

public:
    // Konstruktor - postavlja ime, opseg i proizvodjaca senzora
    Sensor(std::string name, float minRange, float maxRange, Manufacturer *manufacturer);

    // Destruktor
    virtual ~Sensor();

    // Apstraktna metoda koja vraca merenje senzora
    virtual Measurement getMeasurement() const = 0; //Omogućava prepisivanje u podklasama i polimorfizam

    // Vraca ime senzora
    std::string getName() const;

    // Postavlja novo ime senzora
    void setName(const std::string &name);

    // Vraca formatirani string sa informacijama o proizvodjacu
    virtual std::string toString() const;
};

#endif