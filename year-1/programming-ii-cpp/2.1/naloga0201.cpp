#include <iostream>
#include "Thermometer.h"

int main() {
    srand(time(0)); // Inicijalizacija generatora slucajnih brojeva


    Thermometer t1("Room", 15.0f, 25.0f, 50);
    Thermometer t2("Outdoor", -5.0f, 35.0f, 60);

    Thermometer* t3 = new Thermometer("Fridge", -10.0f, 5.0f, 45);
    Thermometer* t4 = new Thermometer("Engine", 50.0f, 100.0f, 80);
    Thermometer* t5 = new Thermometer("Water", 0.0f, 100.0f, 70);

    // Demonstracija get metoda
    std::cout << "t1 Name: " << t1.getName() << ", Min: " << t1.getMinRange() << ", Max: " << t1.getMaxRange() << ", Weight: " << t1.getWeight() << "g" << std::endl;
    std::cout << "t2 Name: " << t2.getName() << ", Min: " << t2.getMinRange() << ", Max: " << t2.getMaxRange() << ", Weight: " << t2.getWeight() << "g" << std::endl;

    std::cout << "t3 Name: " << t3->getName() << ", Min: " << t3->getMinRange() << ", Max: " << t3->getMaxRange() << ", Weight: " << t3->getWeight() << "g" << std::endl;

    // Demonstracija set metoda
    t1.setName("Indoor");
    t1.setMinRange(10.0f);
    t1.setMaxRange(30.0f);
    t1.setWeight(55);


    // Demonstracija getValue metode
    std::cout << "Current Temperature t1: " << t1.getValue() << std::endl;
    std::cout << "Current Temperature t3: " << t3->getValue()<<std::endl;

    // Demonstracija toString metode
    std::cout << t1.toString() << std::endl;
    std::cout << t3->toString() << std::endl;

    // Brisanje dinamicki alociranih objekata
    delete t3;
    delete t4;
    delete t5;

    return 0;
}