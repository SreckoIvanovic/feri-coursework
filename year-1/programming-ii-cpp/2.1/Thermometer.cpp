//
// Created by KORISNIK on 3/8/2025.
//
#include "Thermometer.h"
#include <cstdlib>
#include <sstream>

Thermometer::Thermometer(const std::string& name, float minRange, float maxRange,unsigned int weight)
    : name(name), minRange(minRange), maxRange(maxRange), weight(weight) {}

std::string Thermometer::getName() const {
    return name;
}

float Thermometer::getMinRange() const {
    return minRange;
}

float Thermometer::getMaxRange() const {
    return maxRange;
}

unsigned int Thermometer::getWeight() const {
    return weight;
}

void Thermometer::setName(const std::string& newName) {
    name = newName;
}

void Thermometer::setMinRange(float newMinRange) {
    minRange = newMinRange;
}

void Thermometer::setMaxRange(float newMaxRange) {
    maxRange = newMaxRange;
}

void Thermometer::setWeight(unsigned int newWeight) {
    weight = newWeight;
}

float Thermometer::getValue() const {
    return minRange + (rand() / (RAND_MAX * 1.0f)) * (maxRange - minRange);
}

std::string Thermometer::toString() const {
    std::ostringstream oss;
    oss << "Thermometer: " << name << ", Range: [" << minRange << ", " << maxRange << "], Weight: " << weight << "g, Value: " << getValue();
    return oss.str();
}