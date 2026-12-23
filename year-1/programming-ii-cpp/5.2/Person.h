#ifndef PERSON_H
#define PERSON_H

#include <string>

// Klasa koja predstavlja osobu sa imenom i prezimenom
class Person {
private:
    std::string firstName; // Ime osobe
    std::string lastName;  // Prezime osobe

public:
    // Konstruktor koji inicijalizuje ime i prezime osobe
    Person(const std::string& firstName, const std::string& lastName);

    // Funkcija koja vraca ime osobe
    std::string getFirstName() const;

    // Funkcija koja vraca prezime osobe
    std::string getLastName() const;

    // Funkcija koja postavlja ime osobe
    void setFirstName(const std::string& firstName);

    // Funkcija koja postavlja prezime osobe
    void setLastName(const std::string& lastName);

    // Funkcija koja vraca string reprezentaciju osobe
    std::string toString() const;
};

#endif