#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Hub.h"
#include "Manufacturer.h"
#include "Thermometer.h"
#include "InfraredThermometer.h"
#include "DigitalThermometer.h"

int main() {
    // Inicijalizacija generatora slucajnih brojeva
    srand(static_cast<unsigned int>(time(nullptr)));

    // Kreiranje proizvodjaca Bosch
    Manufacturer* bosch = new Manufacturer("Bosch", "Germany");

    // Kreiranje huba sa cetiri kanala
    Hub mainHub("Main Hub", bosch, Channels::Four);

    // Dodavanje razlicitih tipova termometara u hub
    mainHub.addThermometer(new Thermometer("Kitchen", -10.0f, 50.0f, bosch, TemperatureUnit::Celsius));
    mainHub.addThermometer(new Thermometer("Outdoor", -5.0f, 40.0f, bosch, TemperatureUnit::Fahrenheit));
    mainHub.addThermometer(new InfraredThermometer("Lab", 0.0f, 100.0f, bosch, TemperatureUnit::Kelvin, 60.0f));
    mainHub.addThermometer(new DigitalThermometer("Garage", -20.0f, 80.0f, bosch, TemperatureUnit::Celsius, 0.5f));

    // Ispis informacija o hubu
    std::cout << mainHub.toString();

    // Ispis trenutnih merenja sa svih termometara
    std::cout << "\nMerenja:\n";
    mainHub.printMeasurements();

    // Oslobadjanje memorije za proizvodjaca
    delete bosch;

    return 0;
}