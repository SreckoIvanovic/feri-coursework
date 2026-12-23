#ifndef MEASUREMENT_H
#define MEASUREMENT_H

#include "DateTime.h"

class Measurement {
private:
    double value;
    DateTime time;

public:
    Measurement(double value, DateTime time);

    double getValue() const;
    DateTime getTime() const;
};

#endif
