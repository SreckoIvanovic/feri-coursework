#include "Hub.h"
#include "InfraredThermometer.h"
#include <algorithm>
#include <iostream>
#include "PrintIfInfrared.h"

// Implementacija metode koja sortira vektor termometara prema funkciji poredjenja
void Hub::sort(bool (*f)(std::shared_ptr<Thermometer>, std::shared_ptr<Thermometer>)) {
    std::sort(thermometers.begin(), thermometers.end(), f);
}

// Implementacija metode koja pronalazi prvi termometar koji ispunjava uslov
std::shared_ptr<Thermometer> Hub::find(bool (*f)(std::shared_ptr<Thermometer>)) {
    auto it = std::find_if(thermometers.begin(), thermometers.end(), f);
    if (it != thermometers.end()) {
        return *it;  // Vraca pokazivac na prvi pronadjeni termometar
    } else {
        return nullptr;  // Ako nijedan ne zadovoljava uslov, vraca nullptr
    }
}

// Implementacija metode koja ispisuje termometre prema funkcijskom objektu
void Hub::printThermometers(PrintIfInfrared f) {
    std::for_each(thermometers.begin(), thermometers.end(), f);
}

// Implementacija metode koja broji termometre prema funkciji uslova
unsigned int Hub::countThermometers(bool (*f)(std::shared_ptr<Thermometer>)) {
    return std::count_if(thermometers.begin(), thermometers.end(), f);
}
