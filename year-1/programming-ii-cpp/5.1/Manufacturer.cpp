#include "Manufacturer.h"

// Konstruktor koji inicijalizuje proizvodjaca sa imenom i okrugom
Manufacturer::Manufacturer(const std::string &name, const std::string &county)
    : name(name), county(county) {}

// Vraca ime proizvodjaca
const std::string &Manufacturer::getName() const { return name; }

// Postavlja novo ime proizvodjaca
void Manufacturer::setName(const std::string &name) { this->name = name; }

// Vraca naziv okruga proizvodjaca
const std::string &Manufacturer::getCounty() const { return county; }

// Postavlja novi naziv okruga proizvodjaca
void Manufacturer::setCounty(const std::string &county) { this->county = county; }

// Vraca string sa podacima o proizvodjacu
std::string Manufacturer::toString() const {
    return "Manufacturer: " + name + " (" + county + ")";
}
