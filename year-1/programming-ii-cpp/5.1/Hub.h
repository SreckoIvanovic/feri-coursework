#ifndef HUB_H
#define HUB_H

#include <vector>
#include <string>
#include "Thermometer.h"
#include "Manufacturer.h"

// Enumeracija koja definise moguci broj kanala za hub
enum class Channels { Two = 2, Four = 4, Eight = 8 };

class Hub {
private:
    std::string name; // Ime huba
    Manufacturer* manufacturer; // Pokazivac na proizvodjaca
    std::vector<Thermometer*> thermometers; // Lista povezanih termometara
    Channels channels; // Broj dostupnih kanala

public:
    // Konstruktor koji postavlja ime, proizvodjaca i broj kanala
    Hub(const std::string& name, Manufacturer* manufacturer, Channels channels);

    // Destruktor koji oslobadja memoriju zauzetu za termometre
    virtual ~Hub();

    // Dodaje termometar u hub ako ima slobodnih kanala
    void addThermometer(Thermometer* thermometer);

    // Vraca pokazivac na termometar na zadatom indeksu
    Thermometer* getThermometer(unsigned int index) const;

    // Ispisuje merenja svih termometara povezanih sa hubom
    void printMeasurements() const;

    // Vraca string sa informacijama o hubu i povezanim termometrima
    std::string toString() const;

    // Vraca broj dostupnih kanala
    Channels getChannels() const;
};

#endif
