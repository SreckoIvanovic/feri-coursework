#ifndef MANUFACTURER_H
#define MANUFACTURER_H

#include <string>

class Manufacturer {
private:
    std::string name;
    std::string country;

public:
    Manufacturer(std::string name = "", std::string country = "");

    std::string getName() const;
    std::string getCountry() const;

    std::string toString() const;
};

#endif
