#include "Manufacturer.h"

Manufacturer::Manufacturer(const std::string &name, const std::string &county) 
    : name(name), county(county) {}

const std::string &Manufacturer::getName() const { return name; }
void Manufacturer::setName(const std::string &name) { this->name = name; }
const std::string &Manufacturer::getCounty() const { return county; }
void Manufacturer::setCounty(const std::string &county) { this->county = county; }

std::string Manufacturer::toString() const {
    return "Manufacturer: " + name + " (" + county + ")";
}