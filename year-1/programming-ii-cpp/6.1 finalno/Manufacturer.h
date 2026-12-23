//
// Created by Dragana on 12. 03. 2025.
//

#ifndef TASK0401_MANUFACTURER_H
#define TASK0401_MANUFACTURER_H

#include <string>

// Klasa koja predstavlja proizvodjaca
class Manufacturer
{
private:
    std::string name;     // Ime proizvodjaca
    std::string country;  // Drzava proizvodjaca

public:
    // Konstruktor koji postavlja ime i drzavu
    Manufacturer(const std::string &name, const std::string &country);

    // Vraca referencu na ime
    const std::string &getName() const;

    // Postavlja novo ime
    void setName(const std::string &name);

    // Vraca referencu na drzavu
    const std::string &getCountry() const;

    // Postavlja novu drzavu
    void setCountry(const std::string &country);

    // Vraca ime i drzavu kao jedan string
    std::string toString() const;
};

#endif // TASK0401_MANUFACTURER_H