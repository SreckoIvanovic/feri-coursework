#include "Measurement.h"
#include <sstream>

Measurement::Measurement()
    : m_value(0.0f), m_dateTime()
{
    // Ovdje ostavite komentare iz 4.1, ako ih imate
}

Measurement::Measurement(float value, const DateTime& dateTime)
    : m_value(value), m_dateTime(dateTime)
{
    // Ovdje ostavite komentare iz 4.1, ako ih imate
}

// Get/Set metode
float Measurement::getValue() const
{
    return m_value;
}

void Measurement::setValue(float value)
{
    m_value = value;
}

DateTime Measurement::getDateTime() const
{
    return m_dateTime;
}

void Measurement::setDateTime(const DateTime& dateTime)
{
    m_dateTime = dateTime;
}

// Metoda za ispis
std::string Measurement::toString() const
{
    std::ostringstream oss;
    oss << "Measurement Value: " << m_value
        << ", DateTime: " << m_dateTime.toString();
    return oss.str();
}
