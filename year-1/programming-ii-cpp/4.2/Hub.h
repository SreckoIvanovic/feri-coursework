#ifndef HUB_H
#define HUB_H
#include <string>
#include <vector>
#include "Manufacturer.h"
#include "Location.h"
#include "Thermometer.h"
#include "Measurement.h"

class Hub
{
private:
    std::string m_name;
    Location m_location;            // Lokacija Huba
    Manufacturer* m_manufacturer;   // Dinamički alociran proizvođač
    std::vector<Thermometer*> m_thermometers;
    std::vector<Measurement> m_measurements;

public:
    // Konstruktor – prema UML: (name, manufacturerName, country)
    Hub(const std::string& name,
        const std::string& manufacturerName,
        const std::string& country);

    // Destruktor – briše dinamički alociranog proizvođača i termometre
    ~Hub();

    // Get/Set metode za ime
    std::string getName() const;
    void setName(const std::string& name);

    // Get/Set metode za lokaciju
    Location getLocation() const;
    void setLocation(const Location& location);

    // Metode za manufacturer
    Manufacturer* getManufacturer() const;
    void setManufacturer(const std::string& name, const std::string& country);

    // Metode za upravljanje termometrima
    void addThermometer(Thermometer* thermometer);
    void removeThermometer(int index);
    Thermometer* getThermometer(int index) const;
    int getThermometersCount() const;
    void acquisition(); // Kupi mjerenja sa svih termometara
    void printMeasurements() const; // Stampa sva mjerenja

    // toString metoda
    std::string toString() const;
};
#endif