#include "dodatna.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <ctime>

Password::Password(std::string val, unsigned int d, unsigned int m, unsigned int y)
    : value(val), day(d), month(m), year(y) {}

std::string Password::getValue() const { return value; }
unsigned int Password::getDay() const { return day; }
unsigned int Password::getMonth() const { return month; }
unsigned int Password::getYear() const { return year; }

void Password::setValue(const std::string& newVal) { value = newVal; }
void Password::setDate(unsigned int d, unsigned int m, unsigned int y) {
    day = d; month = m; year = y;
}

std::string Password::toString() const {
    return "Password: " + value + ", Date: " + std::to_string(day) + "/" + std::to_string(month) + "/" + std::to_string(year);
}
