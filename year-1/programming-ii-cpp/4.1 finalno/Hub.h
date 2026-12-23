#ifndef HUB_H
#define HUB_H

#include <vector>
#include<string>
#include "Thermometer.h"
#include "Manufacturer.h"

enum class Channels {
    Two = 2,
    Four = 4,
    Eight = 8
};

// Klasa Hub predstavlja centralni uredaj koji upravlja vise termometara.
class Hub {
private:
    std::string name;
    Manufacturer* manufacturer;  // Pokazivac na proizvodjaca haba
    std::vector<Thermometer> thermometers;  // Lista termometara povezanih sa habom
    Channels channels;

public:

    Hub(const std::string& name, Manufacturer* manufacturer, Channels channels);


    // Dodaje termometar u listu haba
    bool addThermometer(const Thermometer& thermometer);

    // Vraca termometar sa odredjenog indeksa
    Thermometer getThermometer(unsigned int index) const;

    // Ispisuje sve izmjerene vrednosti termometara.
    void printMeasurements() const;

    // Vraca tekstualni opis haba i svih njegovih termometara.
    std::string toString() const;
    Channels getChannels() const;
};

#endif