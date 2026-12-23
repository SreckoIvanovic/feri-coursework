#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Hub.h"
#include "Manufacturer.h"
#include "Thermometer.h"

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    Manufacturer* bosch = new Manufacturer("Bosch", "Germany");

    Hub mainHub("Main Hub", bosch, Channels::Two);


    bool added1 = mainHub.addThermometer(Thermometer("Kitchen", -10.0f, 50.0f, bosch, TemperatureUnit::Celsius, 60));
    bool added2 = mainHub.addThermometer(Thermometer("Outdoor", -5.0f, 40.0f, bosch, TemperatureUnit::Fahrenheit, 70));
    bool added3 = mainHub.addThermometer(Thermometer("Lab", 0.0f, 100.0f, bosch, TemperatureUnit::Kelvin, 80));

    std::cout << "Dodavanje termometara:\n";
    std::cout << "T1: " << (added1 ? "Uspjesno" : "Neuspjesno") << "\n";
    std::cout << "T2: " << (added2 ? "Uspjesno" : "Neuspjesno") << "\n";
    std::cout << "T3: " << (added3 ? "Uspjesno" : "Neuspjesno") << "\n\n";

    std::cout << mainHub.toString();

    std::cout << "\nMerenja:\n";
    mainHub.printMeasurements();

    delete bosch;

    return 0;
}