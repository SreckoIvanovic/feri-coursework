#include "Thermometer.h"

// Konstruktor
Thermometer::Thermometer(const std::string& name,
                         const Manufacturer& manufacturer,
                         const Range& range,
                         TemperatureUnit unit)
    : m_name(name),
      m_manufacturer(manufacturer),
      m_range(range),
      m_unit(unit)
{
    // Ovdje ostavite komentare iz 4.1, ako ih imate
}

// Get/Set metode
std::string Thermometer::getName() const
{
    return m_name;
}

void Thermometer::setName(const std::string& name)
{
    m_name = name;
}

Manufacturer Thermometer::getManufacturer() const
{
    return m_manufacturer;
}

void Thermometer::setManufacturer(const Manufacturer& manufacturer)
{
    m_manufacturer = manufacturer;
}

Range Thermometer::getRange() const
{
    return m_range;
}

void Thermometer::setRange(const Range& range)
{
    m_range = range;
}

TemperatureUnit Thermometer::getUnit() const
{
    return m_unit;
}

void Thermometer::setUnit(TemperatureUnit unit)
{
    m_unit = unit;
}

Measurement Thermometer::getMeasurement() const
{
    // Generate random value within range
    float randomValue = m_range.getMin() + static_cast<float>(rand()) /
                      (static_cast<float>(RAND_MAX/(m_range.getMax() - m_range.getMin())));

    // Get current time
    DateTime currentTime = DateTime::getCurrentDateTime();

    return Measurement(randomValue, currentTime);
}
// toString metoda – može konvertovati vrijednosti u odgovarajuću jedinicu ako je potrebno
std::string Thermometer::toString(TemperatureUnit unit) const
{
    std::string unitStr;
    switch (unit)
    {
        case TemperatureUnit::Celsius:     unitStr = "Celsius"; break;
        case TemperatureUnit::Fahrenheit:  unitStr = "Fahrenheit"; break;
        case TemperatureUnit::Kelvin:      unitStr = "Kelvin"; break;
    }

    return "Thermometer: " + m_name +
           ", Manufacturer: [" + m_manufacturer.toString() + "]" +
           ", Range: [" + std::to_string(m_range.getMin()) + " - " + std::to_string(m_range.getMax()) + "]" +
           ", Unit: " + unitStr;
}
