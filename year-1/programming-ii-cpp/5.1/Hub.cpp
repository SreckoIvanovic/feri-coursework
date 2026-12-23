#include "Hub.h"
#include <iostream>
#include <sstream>

// Konstruktor za klasu Hub koji inicijalizuje ime, proizvodjaca i broj kanala
Hub::Hub(const std::string& name, Manufacturer* manufacturer, Channels channels)
    : name(name), manufacturer(manufacturer), channels(channels) {}

// Destruktor klase Hub koji oslobadja memoriju zauzetu za termometre
Hub::~Hub() {
    for (auto t : thermometers) {
        delete t;
    }
}

// Funkcija koja dodaje termometar u hub ako ima dovoljno slobodnih kanala
void Hub::addThermometer(Thermometer* thermometer) {
    if (thermometers.size() >= static_cast<int>(channels)) {
    }
    thermometers.push_back(thermometer);
}

// Funkcija koja vraca pokazivac na termometar na zadatom indeksu
Thermometer* Hub::getThermometer(unsigned int index) const {
    return thermometers.at(index); // Koristi at() da bi bacao izuzetak ako je indeks van granica
}

// Funkcija koja ispisuje sve merenja iz termometara u hubu
void Hub::printMeasurements() const {
    for (const auto& t : thermometers) {
        std::cout << t->getMeasurement().toString() << std::endl;
    }
}

// Funkcija koja vraca string sa detaljima o hubu i svim povezanim termometrima
std::string Hub::toString() const {
    std::ostringstream oss;
    oss << "Hub: " << name << "\n"
        << "Manufacturer: " << manufacturer->toString() << "\n"
        << "Channels: " << static_cast<int>(channels) << " (max)\n"
        << "Thermometers (" << thermometers.size() << "):\n";
    for (const auto& t : thermometers) {
        oss << " - " << t->toString() << "\n";
    }
    return oss.str();
}

// Funkcija koja vraca broj dostupnih kanala u hubu
Channels Hub::getChannels() const {
    return channels;
}