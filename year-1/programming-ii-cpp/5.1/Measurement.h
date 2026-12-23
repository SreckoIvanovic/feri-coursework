#ifndef MEASUREMENT_H
#define MEASUREMENT_H

#include "DateTime.h"

// Klasa Measurement cuva izmjerenu vrednost i vreme
class Measurement {
private:
    float value;
    DateTime dateTime;

public:
    // Konstruktor klase Measurement
    Measurement(float value, const DateTime& dateTime);

    float getValue() const;
    DateTime getDateTime() const;

    // Vraca izmjerenu vrednost u tekstualnom formatu
    std::string toString() const;
};

#endif