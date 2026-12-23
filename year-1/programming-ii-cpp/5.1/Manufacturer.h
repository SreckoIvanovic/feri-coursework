#ifndef TASK0401_MANUFACTURER_H
#define TASK0401_MANUFACTURER_H

#include <string>

// Klasa koja predstavlja proizvodjaca sa imenom i okrugom
class Manufacturer {
private:
    std::string name;   // Ime proizvodjaca
    std::string county; // Okrug proizvodjaca

public:
    // Konstruktor koji postavlja ime i okrug proizvodjaca
    Manufacturer(const std::string &name, const std::string &county);

    // Vraca ime proizvodjaca
    const std::string &getName() const;

    // Postavlja novo ime proizvodjaca
    void setName(const std::string &name);

    // Vraca naziv okruga proizvodjaca
    const std::string &getCounty() const;

    // Postavlja novi naziv okruga proizvodjaca
    void setCounty(const std::string &county);

    // Vraca string sa podacima o proizvodjacu
    std::string toString() const;
};

#endif