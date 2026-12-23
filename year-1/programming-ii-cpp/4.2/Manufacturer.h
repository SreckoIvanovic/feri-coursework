#ifndef MANUFACTURER_H
#define MANUFACTURER_H
#include <string>

class Manufacturer
{
private:
    std::string m_name;
    std::string m_country;

public:
    // Konstruktor sa parametrima
    Manufacturer(const std::string& name, const std::string& country);

    // Get/Set metode
    std::string getName() const;
    void setName(const std::string& name);

    std::string getCountry() const;
    void setCountry(const std::string& country);

    // Metoda za ispis u string
    std::string toString() const;
};
#endif