#ifndef HUB_H
#define HUB_H

#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include "Thermometer.h"

// Deklaracija klase koja se koristi kao parametar
class PrintIfInfrared;

// Klasa Hub cuva listu termometara i omogucava rad sa njima
class Hub {
private:
    // Lista pametnih pokazivaca na termometre
    std::vector<std::shared_ptr<Thermometer>> thermometers;

public:
    // Dodaje novi termometar u listu
    void add(std::shared_ptr<Thermometer> t) {
        thermometers.push_back(t);
    }

    // Vraca tekstualni prikaz svih termometara
    std::string toString() const {
        std::string result;
        for (const auto& t : thermometers) {
            result += t->toString() + "\n";
        }
        return result;
    }

    // Sortira listu termometara prema funkciji koja se prosledi kao pokazivac
    void sort(bool (*f)(std::shared_ptr<Thermometer>, std::shared_ptr<Thermometer>));

    // Pronalazi prvi termometar koji zadovoljava uslov definisan funkcijom
    std::shared_ptr<Thermometer> find(bool (*f)(std::shared_ptr<Thermometer>));

    // Ispisuje sve termometre koji zadovoljavaju kriterijum iz funkcijskog objekta
    void printThermometers(PrintIfInfrared f);

    // Broji sve termometre koji zadovoljavaju dati uslov
    unsigned int countThermometers(bool (*f)(std::shared_ptr<Thermometer>));
};

#endif