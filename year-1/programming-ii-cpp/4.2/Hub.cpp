#include "Hub.h"
#include <sstream>
#include <iostream>
// Konstruktor
Hub::Hub(const std::string& name,
         const std::string& manufacturerName,
         const std::string& country)
    : m_name(name), m_manufacturer(nullptr)
{
    // Dinamičko kreiranje Manufacturer objekta
    m_manufacturer = new Manufacturer(manufacturerName, country);
    // Lokaciju možete postaviti naknadno preko setLocation
}

// Destruktor – brisanje dinamički alociranih objekata
Hub::~Hub()
{
    delete m_manufacturer;
    m_manufacturer = nullptr;

    for (auto* t : m_thermometers)
    {
        delete t;
    }
    m_thermometers.clear();
}

// Get/Set metode za ime
std::string Hub::getName() const
{
    return m_name;
}

void Hub::setName(const std::string& name)
{
    m_name = name;
}

// Get/Set metode za lokaciju
Location Hub::getLocation() const
{
    return m_location;
}

void Hub::setLocation(const Location& location)
{
    m_location = location;
}

// Metode za manufacturer
Manufacturer* Hub::getManufacturer() const
{
    return m_manufacturer;
}

void Hub::setManufacturer(const std::string& name, const std::string& country)
{
    if (m_manufacturer)
    {
        delete m_manufacturer;
    }
    m_manufacturer = new Manufacturer(name, country);
}

// Metode za upravljanje termometrima
void Hub::addThermometer(Thermometer* thermometer)
{
    m_thermometers.push_back(thermometer);
}

void Hub::removeThermometer(int index)
{
    if (index < 0 || index >= static_cast<int>(m_thermometers.size())) return;
    delete m_thermometers[index];
    m_thermometers.erase(m_thermometers.begin() + index);
}

Thermometer* Hub::getThermometer(int index) const
{
    if (index < 0 || index >= static_cast<int>(m_thermometers.size())) return nullptr;
    return m_thermometers[index];
}

int Hub::getThermometersCount() const
{
    return static_cast<int>(m_thermometers.size());
}

void Hub::acquisition()
{
    m_measurements.clear(); // Clear previous measurements
    for (const auto& thermometer : m_thermometers)
    {
        m_measurements.push_back(thermometer->getMeasurement());
    }
}

// Updated printMeasurements method
void Hub::printMeasurements() const
{
    for (const auto& measurement : m_measurements)
    {
        std::cout << measurement.toString() << std::endl;
    }
}

// toString metoda
std::string Hub::toString() const
{
    std::ostringstream oss;
    oss << "Hub Name: " << m_name << "\n"
        << "Location: " << m_location.toString() << "\n"
        << "Manufacturer: " << (m_manufacturer ? m_manufacturer->toString() : "N/A") << "\n"
        << "Number of thermometers: " << m_thermometers.size();
    return oss.str();
}