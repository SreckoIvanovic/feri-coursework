#ifndef THERMOMETER_H
#define THERMOMETER_H

#include <string>
#include <iostream>

class Thermometer {
private:
    std::string name;
    float minRange;
    float maxRange;
    unsigned int weight;

public:
    Thermometer(const std::string& name, float minRange, float maxRange, unsigned int weight);

    std::string getName() const;
    float getMinRange() const;
    float getMaxRange() const;
    unsigned int getWeight() const;

    void setName(const std::string& name);
    void setMinRange(float minRange);
    void setMaxRange(float maxRange);
    void setWeight(unsigned int weight);

    float getValue() const;
    std::string toString() const;
};

// Prijateljski operator << da radi ispis Thermometer objekta
inline std::ostream& operator<<(std::ostream& os, const Thermometer& t) {
    return os << t.toString();
}

#endif
