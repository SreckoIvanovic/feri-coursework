#ifndef SPARSEMATRIX2D_H
#define SPARSEMATRIX2D_H

#include <iostream>
#include <vector>
#include <stdexcept>
#include <sstream>
#include <cmath>
#include "Point.h"

// Sablonski razred Element
// Predstavlja jedan nenulti element matrice sa pozicijom (x, y) i vrednoscu
template <typename T>
class Element {
private:
    unsigned int x, y;
    T value;

public:
    // Konstruktor sa koordinatama i vrednoscu
    Element(unsigned int x, unsigned int y, T value)
        : x(x), y(y), value(value) {}

    // Postavljaju nove vrednosti
    void setX(unsigned int x) { this->x = x; }
    void setY(unsigned int y) { this->y = y; }
    void setValue(T value) { this->value = value; }

    // Vracaju koordinate i vrednost
    unsigned int getX() const { return x; }
    unsigned int getY() const { return y; }
    T getValue() const { return value; }
};

// Sablonski razred SparseMatrix2D
// Redka matrica koja cuva samo nenulte elemente
template <typename T>
class SparseMatrix2D {
private:
    std::vector<Element<T>> elements; // svi sacuvani nenulti elementi
    unsigned int sizeX, sizeY;        // dimenzije matrice
    T defaultElement;                 // podrazumevana vrednost

public:
    // Konstruktor postavlja dimenzije i default vrednost
    SparseMatrix2D(unsigned int sizeX, unsigned int sizeY, T defaultElement)
        : sizeX(sizeX), sizeY(sizeY), defaultElement(defaultElement) {}

    // Postavlja novu vrednost na poziciju (x, y) ili azurira ako vec postoji
    void set(unsigned int x, unsigned int y, T value) {
        if (x >= sizeX || y >= sizeY)
            throw std::out_of_range("Koordinate su van matrice.");

        for (auto& el : elements) {
            if (el.getX() == x && el.getY() == y) {
                el.setValue(value);
                return;
            }
        }

        elements.emplace_back(x, y, value); // dodaje novi element
    }

    // Vraca vrednost na poziciji (x, y), ili default ako element ne postoji
    T at(unsigned int x, unsigned int y) const {
        if (x >= sizeX || y >= sizeY)
            throw std::out_of_range("Koordinate su van matrice.");

        for (const auto& el : elements) {
            if (el.getX() == x && el.getY() == y)
                return el.getValue();
        }

        return defaultElement;
    }

    // Vraca dimenzije matrice
    unsigned int getSizeX() const { return sizeX; }
    unsigned int getSizeY() const { return sizeY; }

    // Vraca sve sacuvane elemente
    const std::vector<Element<T>>& getElements() const { return elements; }
};

// Genericka sablonska funkcija za sabiranje dve matrice
template <typename T>
SparseMatrix2D<T> sumMatrix(const SparseMatrix2D<T>& a, const SparseMatrix2D<T>& b) {
    if (a.getSizeX() != b.getSizeX() || a.getSizeY() != b.getSizeY())
        throw std::invalid_argument("Matrice nisu istih dimenzija.");

    // Formira novu matricu sa istim dimenzijama i default vrednoscu
    SparseMatrix2D<T> result(a.getSizeX(), a.getSizeY(), T());

    // Sabira elemente po pozicijama i upisuje samo nenulte
    for (unsigned int x = 0; x < a.getSizeX(); ++x) {
        for (unsigned int y = 0; y < a.getSizeY(); ++y) {
            T sum = a.at(x, y) + b.at(x, y);
            if (sum != result.at(0, 0))
                result.set(x, y, sum);
        }
    }

    return result;
}

// Specijalizacija za Point – sabira tacke (x1+x2, y1+y2)
template <>
SparseMatrix2D<Point> sumMatrix(const SparseMatrix2D<Point>& a, const SparseMatrix2D<Point>& b) {
    if (a.getSizeX() != b.getSizeX() || a.getSizeY() != b.getSizeY())
        throw std::invalid_argument("Matrice nisu istih dimenzija.");

    Point zero(0, 0);
    SparseMatrix2D<Point> result(a.getSizeX(), a.getSizeY(), zero);

    // Ako oba elementa nisu (0,0), saberi i upisi
    for (unsigned int x = 0; x < a.getSizeX(); ++x) {
        for (unsigned int y = 0; y < a.getSizeY(); ++y) {
            Point p1 = a.at(x, y);
            Point p2 = b.at(x, y);
            if (!(p1.getX() == 0 && p1.getY() == 0 && p2.getX() == 0 && p2.getY() == 0)) {
                result.set(x, y, Point(p1.getX() + p2.getX(), p1.getY() + p2.getY()));
            }
        }
    }

    return result;
}

#endif