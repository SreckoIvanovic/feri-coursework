#include "Measurement.h"

Measurement::Measurement(double value, DateTime time)
    : value(value), time(time) {}

double Measurement::getValue() const {
    return value;
}

DateTime Measurement::getTime() const {
    return time;
}
