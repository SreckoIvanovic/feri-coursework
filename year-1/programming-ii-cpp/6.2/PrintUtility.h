#ifndef TASK0601_PRINTUTILITY_H
#define TASK0601_PRINTUTILITY_H

#include "ColorCode.h"
#include <string>
#include <iostream>
// More code info https://gist.github.com/fnky/458719343aabd01cfb17a3a4f7296797
class PrintUtility {
private:
    // Privatni konstruktor, kako bi se sprecila instanciranja ove klase
    PrintUtility() = default;
public:
    // Statična funkcija za ispisivanje stringa u određenoj boji
    static void print(const ColorCode &color, const std::string& str);
    // Statična funkcija za ispisivanje stringa više puta u određenoj boji
    static void printSequence(const ColorCode &color, const std::string& str, unsigned int n);
};

#endif //TASK0601_PRINTUTILITY_H
