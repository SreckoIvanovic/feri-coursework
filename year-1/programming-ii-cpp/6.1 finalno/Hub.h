#ifndef HUB_H
#define HUB_H

#include <string>
#include <vector>
#include "Manufacturer.h"
#include "Sensor.h"
#include "Thermometer.h"
#include "InfraredThermometer.h"

// Klasa koja predstavlja hub za senzore
class Hub
{
private:
    std::string name;                   // Ime huba
    Manufacturer *manufacturer;        // Pokazivac na proizvodjaca
    std::vector<Sensor *> sensors;     // Lista senzora povezanih sa hubom

public:
    // Konstruktor koji postavlja ime i proizvodjaca
    Hub(std::string name, Manufacturer *manufacturer);

    // Destruktor koji oslobadja memoriju za senzore
    virtual ~Hub();

    // Dodaje novi senzor u hub
    void addSensor(Sensor *sensor);

    // Vraca pokazivac na senzor sa zadatim indeksom
    Sensor *getSensor(unsigned int index) const;

    // Vraca senzor sa najnizom merenom vrednoscu
    Sensor *getColdestThermometer() const;

    // Ispisuje sva merenja senzora
    void printMeasurements() const;

    // Vraca opis huba kao string
    std::string toString() const;
};

#endif