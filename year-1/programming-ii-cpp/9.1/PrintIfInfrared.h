#ifndef PRINTIFINFRARED_H
#define PRINTIFINFRARED_H

// Ukljucivanje potrebnih biblioteka i zaglavlja
#include <memory>
#include <iostream>
#include "Thermometer.h"
#include "InfraredThermometer.h"

// Klasa koja se koristi kao funktor za ispis infrared termometara
class PrintIfInfrared {
public:
    // Operator funkcije koji se poziva za svaki termometar iz liste
    void operator()(std::shared_ptr<Thermometer> t) {
        // Pokusaj kastovanja pokazivaca na InfraredThermometer
        auto ir = std::dynamic_pointer_cast<InfraredThermometer>(t);
        // Ako kastovanje uspe, ispisuje se string reprezentacija objekta
        if (ir != nullptr) {
            std::cout << ir->toString() << std::endl;
        }
    }
};

#endif
