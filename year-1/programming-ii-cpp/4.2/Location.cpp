#include "Location.h"

Location::Location()
    : m_latitude(0.0f), m_longitude(0.0f), m_locationType(LocationType::Atmospheric)
{
    // Ovdje ostavite komentare iz 4.1, ako ih imate
}

Location::Location(float latitude, float longitude, LocationType locationType)
    : m_latitude(latitude), m_longitude(longitude), m_locationType(locationType)
{
    // Ovdje ostavite komentare iz 4.1, ako ih imate
}

// Get/Set metode
float Location::getLatitude() const
{
    return m_latitude;
}

void Location::setLatitude(float latitude)
{
    m_latitude = latitude;
}

float Location::getLongitude() const
{
    return m_longitude;
}

void Location::setLongitude(float longitude)
{
    m_longitude = longitude;
}

LocationType Location::getLocationType() const
{
    return m_locationType;
}

void Location::setLocationType(LocationType locationType)
{
    m_locationType = locationType;
}

// Metoda za ispis
std::string Location::toString() const
{
    std::string typeStr;
    switch (m_locationType)
    {
        case LocationType::Aquatic:      typeStr = "Aquatic"; break;
        case LocationType::Atmospheric:  typeStr = "Atmospheric"; break;
        case LocationType::HumanMade:    typeStr = "HumanMade"; break;
    }
    return "Location(" + std::to_string(m_latitude) + ", " +
           std::to_string(m_longitude) + ", " + typeStr + ")";
}
