#ifndef MEASUREMENT_H
#define MEASUREMENT_H

#include "DateTime.h"

// Klasa koja predstavlja jedno merenje sa vrednoscu i vremenom merenja
class Measurement
{
private:
    float value;       // Vrednost merenja
    DateTime dateTime; // Datum i vreme kada je merenje izvrseno

public:
    // Konstruktor - postavlja vrednost i datum-vreme
    Measurement(float value, DateTime dateTime);

    // Vraca vrednost merenja
    float getValue() const;

    // Vraca formatiran string sa informacijama o merenju
    std::string toString() const;
};

#endif // MEASUREMENT_H