#include "PrintUtility.h"
#include<iostream>
#include<string>
// Statička funkcija za ispisivanje stringa u određenoj boji
void PrintUtility::print(const ColorCode &color, const std::string& str) {
    // Ispisivanje stringa u boji, koristi ANSI escape kodove za boje
    std::cout << "\033[" << (int)color << "m" << str << "\033[0m"; // \033[0m resetuje boju
}
// Statička funkcija za ispisivanje stringa više puta u određenoj boji
void PrintUtility::printSequence(const ColorCode &color, const std::string& str, unsigned int n) {
    for(unsigned int i = 0; i < n; i++)
        print(color, str); // Pozivanje print funkcije za svaki ispis
}