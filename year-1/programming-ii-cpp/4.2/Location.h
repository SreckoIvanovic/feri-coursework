#ifndef LOCATION_H
#define LOCATION_H
#include <string>
#include "LocationType.h"

class Location
{
private:
    float m_latitude;
    float m_longitude;
    LocationType m_locationType;

public:
    // Konstruktor bez parametara
    Location();

    // Konstruktor sa parametrima
    Location(float latitude, float longitude, LocationType locationType);

    // Get/Set metode
    float getLatitude() const;
    void setLatitude(float latitude);

    float getLongitude() const;
    void setLongitude(float longitude);

    LocationType getLocationType() const;
    void setLocationType(LocationType locationType);

    // Metoda za ispis
    std::string toString() const;
};
#endif