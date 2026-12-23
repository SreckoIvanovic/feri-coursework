#include "Manufacturer.h"

Manufacturer::Manufacturer(std::string name, std::string country)
    : name(name), country(country) {}

std::string Manufacturer::getName() const {
    return name;
}

std::string Manufacturer::getCountry() const {
    return country;
}

std::string Manufacturer::toString() const {
    return name + " (" + country + ")";
}
