#include "DateTime.h"
#include <iostream>

int main() {
    // Kreiranje objekata DateTime sa razlicitim vrednostima
    DateTime dt1(4, 3, 2025, 14, 5, 30);
    DateTime dt2(31, 2, 2023, 12, 0, 0); // Nevalidan datum-treba biti postavljen na default
    DateTime dt3(15, 7, 2020, 23, 59, 59);

    // Prikazivanje informacija
    std::cout << "Date and time 1: " << dt1.toString() << std::endl;
    std::cout << "Date and time 2: " << dt2.toString() << std::endl;
    std::cout << "Date and time 3: " << dt3.toString() << std::endl;

    // Promena timeZone vrednosti
    std::cout << "Current UTC: " << DateTime::getTimeZone() << std::endl;
    DateTime::setTimeZone(-5);
    std::cout << "Changed UTC: " << DateTime::getTimeZone() << std::endl;

    // Koristimo metodu daysBetween da izračunamo broj dana između datuma
    int days = DateTime::daysBetween(dt1, dt2);
    std::cout << "Broj dana izmedju datuma: " << days << std::endl;
    return 0;
}