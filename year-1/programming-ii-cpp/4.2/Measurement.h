#ifndef MEASUREMENT_H
#define MEASUREMENT_H
#include "DateTime.h"
#include <string>

class Measurement
{
private:
    float m_value;
    DateTime m_dateTime;

public:
    // Konstruktor bez parametara
    Measurement();

    // Konstruktor sa parametrima
    Measurement(float value, const DateTime& dateTime);

    // Get/Set metode
    float getValue() const;
    void setValue(float value);

    DateTime getDateTime() const;
    void setDateTime(const DateTime& dateTime);

    // Metoda za ispis
    std::string toString() const;
};
#endif