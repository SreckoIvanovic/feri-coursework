#include "Sensor.h"
#include <sstream>

// Konstruktor - postavlja ime, opseg, i proizvodjaca senzora
Sensor::Sensor(std::string name, float minRange, float maxRange, Manufacturer *manufacturer)
    : name(name), minRange(minRange), maxRange(maxRange), manufacturer(manufacturer) {}

// Destruktor
Sensor::~Sensor() {}

// Vraca ime senzora
std::string Sensor::getName() const
{
    return name;
}

// Postavlja novo ime senzora
void Sensor::setName(const std::string &name)
{
    this->name = name;
}

// Vraca formatirani string sa informacijama o proizvodjacu
std::string Sensor::toString() const
{
    std::stringstream ss;
    ss << manufacturer->toString(); // Dodaje proizvodjaca u string

    return ss.str();
}