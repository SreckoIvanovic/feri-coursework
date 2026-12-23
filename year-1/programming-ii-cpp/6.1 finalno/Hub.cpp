#include "Hub.h"
#include <iostream>
#include <sstream>
#include <limits>

// Konstruktor - postavlja naziv i proizvodjaca huba
Hub::Hub(std::string name, Manufacturer *manufacturer)
    : name(name), manufacturer(manufacturer)
{
}

// Destruktor - oslobadja memoriju za sve senzore
Hub::~Hub()
{
    for (Sensor *sensor : sensors)
    {
        delete sensor;
    }
}

// Dodaje novi senzor u listu senzora
void Hub::addSensor(Sensor *sensor)
{
    sensors.push_back(sensor);
}

// Vraca pokazivac na senzor sa zadatim indeksom
// Ako je indeks van opsega, vraca nullptr
Sensor *Hub::getSensor(unsigned int index) const
{
    if (index < sensors.size())
        return sensors[index];
    else
        return nullptr;
}

// Ispisuje sve merenja sa pripadajuceg senzora
void Hub::printMeasurements() const
{
    for (const Sensor *sensor : sensors)
    {
        std::cout << sensor->toString() << ": " << sensor->getMeasurement().toString() << std::endl;
    }
}

// Vraca osnovne informacije o hubu u obliku stringa
std::string Hub::toString() const
{
    std::stringstream ss;
    ss << "Hub: " << name << ", Manufacturer: " << manufacturer->toString()
       << ", Number of sensors: " << sensors.size();
    return ss.str();
}