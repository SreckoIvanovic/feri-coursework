#include "Manufacturer.h"

// Konstruktor sa parametrima
Manufacturer::Manufacturer(const std::string& name, const std::string& country)
    : m_name(name), m_country(country)
{

}

// Get/Set metode
std::string Manufacturer::getName() const
{
    return m_name;
}

void Manufacturer::setName(const std::string& name)
{
    m_name = name;
}

std::string Manufacturer::getCountry() const
{
    return m_country;
}

void Manufacturer::setCountry(const std::string& country)
{
    m_country = country;
}

std::string Manufacturer::toString() const
{
    return  m_name + ", Country: " + m_country;
}
