//
// Created by Dragana on 12. 03. 2025.
//

#include "Manufacturer.h"

// Konstruktor - postavlja ime i drzavu proizvodjaca
Manufacturer::Manufacturer(const std::string &name, const std::string &country) : name(name), country(country) {}

// Vraca ime i drzavu kao jedan formatiran string
std::string Manufacturer::toString() const
{
    return name + " (" + country + ")";
}

// Vraca referencu na ime
const std::string &Manufacturer::getName() const
{
    return name;
}

// Postavlja novo ime
void Manufacturer::setName(const std::string &name)
{
    this->name = name;
}

// Vraca referencu na drzavu
const std::string &Manufacturer::getCountry() const
{
    return country;
}

// Postavlja novu drzavu
void Manufacturer::setCountry(const std::string &country)
{
    this->country = country;
}