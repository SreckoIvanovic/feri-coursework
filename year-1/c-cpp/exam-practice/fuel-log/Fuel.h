#ifndef PRIPRAVEPROGA_FUEL_H
#define PRIPRAVEPROGA_FUEL_H
#include <iostream>
#include <vector>
#include "Date.h"

class Fuel {
private:
    Date date;
    unsigned int mileage;
    float fuelAmount;
    std::string fuelType;
    float pricePerLiter;
public:
    Fuel(Date date, unsigned int mileage, float fuelAm, std::string fuelType, float pricePerL);

    std::string toString() const;

    float getPricePerLiter() const{ return pricePerLiter; }

    static std::vector<Fuel> loadFromFile(const std::string &fileName);

    static void saveToFile(const std::vector<Fuel> &athletes, const std::string &fileName);

    static void SortRefuels(std::vector<Fuel> &refuels, bool (*c)(const Fuel&, const Fuel&));
};


#endif //PRIPRAVEPROGA_FUEL_H
