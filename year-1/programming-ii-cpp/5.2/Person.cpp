#include "Person.h"
#include <sstream>

// Konstruktor koji inicijalizuje ime i prezime osobe
Person::Person(const std::string& firstName, const std::string& lastName)
    : firstName(firstName), lastName(lastName) {}

// Vraca ime osobe
std::string Person::getFirstName() const { return firstName; }

// Vraca prezime osobe
std::string Person::getLastName() const { return lastName; }

// Postavlja ime osobe
void Person::setFirstName(const std::string& firstName) { this->firstName = firstName; }

// Postavlja prezime osobe
void Person::setLastName(const std::string& lastName) { this->lastName = lastName; }

// Vraca string koji predstavlja osobu (ime + prezime)
std::string Person::toString() const {
    return firstName + " " + lastName;
}