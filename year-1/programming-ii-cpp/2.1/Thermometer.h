//
// Created by KORISNIK on 3/8/2025.
//
#ifndef THERMOMETER_H  // Provera da li je fajl vec ukljucen, sprecava duplo definisanje
#define THERMOMETER_H  // Definisemo THERMOMETER_H kako bismo sprecili ponovna ukljucivanja

#include <string>
class Thermometer {
private:
    std::string name;
    float minRange; // Minimalna vrednost temperature koju termometar moze izmeriti
    float maxRange; // Maksimalna vrednost temperature koju termometar moze izmeriti
    unsigned int weight; // Tezina
public:
    // Konstruktor koji postavlja naziv, minimalni i maksimalni opseg temperature
    Thermometer(const std::string& name, float minRange, float maxRange, unsigned int weight);

    // Metode za dobijanje vrednosti privatnih promenljivih
    std::string getName() const;
    float getMinRange() const;
    float getMaxRange() const;
    unsigned int getWeight() const;
    // Metode za postavljanje vrednosti privatnih promenljivih
    void setName(const std::string& name);
    void setMinRange(float minRange);
    void setMaxRange(float maxRange);
    void setWeight(unsigned int weight);
    // Metoda koja vraca slucajnu temperaturu izmedju minRange i maxRange
    float getValue() const;

    // Metoda koja vraca string sa informacijama o termometru
    std::string toString() const;
};

#endif // THERMOMETER_H  // Kraj fajla, zatvaramo prethodno definisani #ifndef