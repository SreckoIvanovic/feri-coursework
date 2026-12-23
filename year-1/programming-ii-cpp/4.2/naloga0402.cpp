#include <iostream>
#include "Hub.h"
#include "Location.h"
#include "LocationType.h"
#include "Thermometer.h"
#include "Manufacturer.h"
#include "Range.h"
#include "TemperatureUnit.h"

int main()
{
    Hub hub("Main Hub", "GlobalManufacturer", "Germany");


    Location loc(43.85f, 18.36f, LocationType::Atmospheric);
    hub.setLocation(loc);

    Manufacturer m("ThermTech", "USA");
    Range r1(-20.0f, 50.0f);
    Range r2(0.0f, 100.0f);

    Thermometer* t1 = new Thermometer("Thermo1", m, r1, TemperatureUnit::Celsius);
    Thermometer* t2 = new Thermometer("Thermo2", m, r2, TemperatureUnit::Celsius);

    hub.addThermometer(t1);
    hub.addThermometer(t2);

    hub.acquisition();

    std::cout << "=== Measurements ===" << std::endl;
    hub.printMeasurements();

    std::cout << "\n=== Hub Info ===" << std::endl;
    std::cout << hub.toString() << std::endl;

    return 0;
}