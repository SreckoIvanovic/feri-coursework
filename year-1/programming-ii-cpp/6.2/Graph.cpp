#include "Graph.h"
#include <algorithm>

// Konstruktor klase Graph koji inicijalizuje naslov i podatke grafa
Graph::Graph(const std::string &title, const std::vector<int> &data)
    : title(title), data(data) {}

// Funkcija koja vraća maksimalnu vrednost iz podataka
int Graph::getMaxValue() const {
    if (data.empty()) return 0;  // Ako je vektor prazni, vraća 0
    return *std::max_element(data.begin(), data.end());  // Vraća maksimalnu vrednost
}

// Funkcija koja vraća minimalnu vrednost iz podataka
int Graph::getMinValue() const {
    if (data.empty()) return 0; // Ako su podaci prazni, vraća 0
    return *std::min_element(data.begin(), data.end());  // Vraća minimalnu vrednost
}