#ifndef LINEARQUEUE_H
#define LINEARQUEUE_H

#include <vector>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <cmath>
#include <cstdlib>  // za rand()
#include <ctime>    // za srand()
#include "Point.h"  // klasa Point data u zadatku
#include "Thermometer.h" // dodat termometar

// Sablonski razred koji predstavlja red po principu FIFO (prvi unutra - prvi napolje)
template <typename T>
class LinearQueue {
private:
    std::vector<T> values; // koristi vektor za cuvanje elemenata

public:
    // Vraca broj elemenata u redu
    int size() const { return values.size(); }

    // Vraca prvi element u redu; baca izuzetak ako je red prazan
    T element() const {
        if (values.empty()) throw std::out_of_range("Vrsta je prazna.");
        return values.front();
    }

    // Dodaje novi element na kraj reda
    void add(const T& el) { values.push_back(el); }

    // Uklanja prvi element iz reda; vraca false ako je red vec prazan
    bool remove() {
        if (values.empty()) return false;
        values.erase(values.begin());
        return true;
    }

    // Vraca string koji predstavlja sadrzaj reda
    std::string toString() const {
        std::stringstream ss;
        for (const T& el : values) {
            ss << el << " ";
        }
        return ss.str();
    }

    // Vraca najveci element iz reda; koristi operator >
    T getMax() const {
        if (values.empty()) throw std::out_of_range("Vrsta je prazna.");
        T maxEl = values[0];
        for (const T& el : values) {
            if (el > maxEl) {
                maxEl = el;
            }
        }
        return maxEl;
    }
};

// Specijalizacija metode getMax za tip Point
// Vraca tacku sa najvecom udaljenoscu od koordinatnog pocetka
template <>
Point LinearQueue<Point>::getMax() const {
    if (values.empty()) throw std::out_of_range("Vrsta je prazna.");

    // Lambda funkcija koja racuna udaljenost tacke od pocetka
    auto distance = [](const Point& p) {
        std::stringstream ss;
        int x, y;
        char c;
        ss << p;
        ss >> c >> x >> c >> y >> c;
        return std::sqrt(x * x + y * y);
    };

    Point maxPoint = values[0];
    double maxDist = distance(maxPoint);

    // Poredimo udaljenosti i pamtimo najvecu
    for (const Point& p : values) {
        double d = distance(p);
        if (d > maxDist) {
            maxDist = d;
            maxPoint = p;
        }
    }

    return maxPoint;
}

// Specijalizacija metode getMax za tip Thermometer
// Vraca termometar sa najvecom razlikom izmedju maksimuma i minimuma
template <>
Thermometer LinearQueue<Thermometer>::getMax() const {
    if (values.empty()) throw std::out_of_range("Vrsta je prazna.");

    // Lambda funkcija koja racuna opseg termometra
    auto range = [](const Thermometer& t) {
        return t.getMaxRange() - t.getMinRange();
    };

    Thermometer maxTherm = values[0];
    float maxDiff = range(maxTherm);

    // Poredimo razlike i pamtimo najvecu
    for (const Thermometer& t : values) {
        float diff = range(t);
        if (diff > maxDiff) {
            maxDiff = diff;
            maxTherm = t;
        }
    }

    return maxTherm;
}

// Genericka funkcija koja dodaje n podrazumevanih elemenata u red

#endif
