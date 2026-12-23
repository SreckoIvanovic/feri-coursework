#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>
#include "Hub.h"
#include "Thermometer.h"
#include "InfraredThermometer.h"
#include "Manufacturer.h"
#include "TemperatureUnit.h"
#include "PrintIfInfrared.h"
// Funkcija koja poredi dva termometra prema njihovom minimalnom opsegu merenja
bool ascendingMinRange(std::shared_ptr<Thermometer> a, std::shared_ptr<Thermometer> b) {
    return a->getMinRange() < b->getMinRange();
}

// Funkcija koja proverava da li termometar koristi jedinicu Celsius
bool isCelsius(std::shared_ptr<Thermometer> t) {
    return t->getUnit() == TemperatureUnit::Celsius;
}

// 6. Brojanje termometara kod kojih je minRange < 0

bool isMinRangeUnderZero (std::shared_ptr<Thermometer> t) {
    return t->getMinRange() < 0;
};

int main() {
    // Kreiranje proizvodjaca
    Manufacturer m("Test", "SI");

    // Kreiranje pametnih pokazivaca na razlicite tipove termometara
    std::shared_ptr<Thermometer> t1 = std::make_shared<Thermometer>("T1", -20, 100, m, TemperatureUnit::Celsius);
    std::shared_ptr<Thermometer> t2 = std::make_shared<InfraredThermometer>("IR-200", 0, 200, m, TemperatureUnit::Kelvin, 5);
    std::shared_ptr<Thermometer> t3 = std::make_shared<Thermometer>("T3", -10, 50, m, TemperatureUnit::Celsius);

    // Kreiranje objekta klase Hub i dodavanje termometara u njega
    Hub hub;
    hub.add(t1);
    hub.add(t2);
    hub.add(t3);

    // 2. Pozivanje metode za sortiranje termometara po minRange
    std::cout << "\nSorted thermometers by minRange:\n";
    hub.sort(ascendingMinRange);
    std::cout << hub.toString();

    // 3. Pronalazenje prvog termometra koji koristi jedinicu Celsius
    std::cout << "\n\nThermometer with unit Celsius: \n";
    std::shared_ptr<Thermometer> thermometerCelsius = hub.find(isCelsius);
    if (thermometerCelsius != nullptr)
        std::cout << thermometerCelsius->toString() << std::endl;
    else
        std::cout << "no thermometer" << std::endl;

    // 4. Ispis svih infrared termometara
    std::cout << "\n\nInfrared Thermometers:\n";
    PrintIfInfrared infraredPrinter;
    hub.printThermometers(infraredPrinter);


    std::cout << "\n\nBroj termometara sa minRange < 0:\n";
    unsigned int countUnderZero = hub.countThermometers(isMinRangeUnderZero);
    std::cout << countUnderZero << std::endl;

    return 0;
}