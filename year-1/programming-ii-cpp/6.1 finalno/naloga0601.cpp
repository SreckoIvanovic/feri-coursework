#include <iostream>
#include <cstdlib>
#include <ctime>
#include "Hub.h"
#include "Manufacturer.h"
#include "Sensor.h"
#include "Thermometer.h"
#include "InfraredThermometer.h"
#include "AirPressureSensor.h"
int main() {
    // Inicijalizacija generatora slučajnih brojeva
    srand(static_cast<unsigned int>(time(nullptr)));

    // Kreiranje proizvođača
    Manufacturer* sensorTech = new Manufacturer("Srecko", "Slovenia");

    // Kreiranje huba
    Hub myHub("Smart Hub", sensorTech);

    // Kreiranje i dodavanje senzora
    Sensor* thermo1 = new Thermometer("LivingRoom", -20.0f, 50.0f, sensorTech, TemperatureUnit::Celsius);
    myHub.addSensor(thermo1);

    myHub.addSensor(new InfraredThermometer("Outdoor", -30.0f, 60.0f, sensorTech, TemperatureUnit::Fahrenheit, 2.0f));
    myHub.addSensor(new AirPressureSensor("BMP280", 0.0f, 400.0f, sensorTech));
    // Promjena imena senzora
    thermo1->setName("LivingRoom_Thermo");

    // Ispis informacija o hubu
    std::cout << myHub.toString() << std::endl;

    // Ispis mjerenja
    std::cout << "\nTrenutna mjerenja:" << std::endl;
    myHub.printMeasurements();

    // Oslobađanje memorije
    delete sensorTech;

    return 0;
}