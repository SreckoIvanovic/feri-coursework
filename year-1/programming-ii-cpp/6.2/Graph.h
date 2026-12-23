#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include "ColorCode.h"

// Osnovna klasa koja predstavlja graf sa naslovom i podacima
class Graph {
protected:
    std::string title;        // Naslov grafa
    std::vector<int> data;    // Podaci koji se prikazuju na grafu

public:
    // Konstruktor koji inicijalizuje graf sa naslovom i podacima
    Graph(const std::string &title, const std::vector<int> &data);

    // Virtualni destruktor, omogućava obrisivanje objekata izvedenih klasa
    virtual ~Graph() = default;

    // Funkcija za dobijanje maksimalne vrednosti u podacima
    int getMaxValue() const;

    // Funkcija za dobijanje minimalne vrednosti u podacima
    int getMinValue() const;

    // Čista virtuelna funkcija za prikazivanje grafa, mora biti implementirana u izvedenim klasama
    virtual void show(ColorCode color) const = 0;
};
#endif // GRAPH_H