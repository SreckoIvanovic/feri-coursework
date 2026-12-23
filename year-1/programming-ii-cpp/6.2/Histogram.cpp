#include "Histogram.h"
#include <algorithm>
#include <cmath>

// Konstruktor za inicijalizaciju histograma sa naslovom, podacima i brojem binova
Histogram::Histogram(const std::string &title, const std::vector<int> &data, int numBins)
    : Graph(title, data), numBins(numBins) {}  // Pozivamo konstruktor roditeljske klase Graph

// Funkcija za prikazivanje histograma sa bojama
void Histogram::show(ColorCode color) const {
    if (data.empty()) return;

    int minVal = getMinValue();  // Minimum vrednost u podacima
    int maxVal = getMaxValue();  // Maksimum vrednost u podacima
    double binSize = (maxVal - minVal) / static_cast<double>(numBins);  // Računamo veličinu svakog bin-a

    // Ispisujemo naziv histograma
    PrintUtility::print(color, title + "\n");

    // Iteriramo kroz sve binove
    for (int i = 0; i < numBins; ++i) {
        int binStart = minVal + i * binSize;  // Početak trenutnog bin-a
        int binEnd = (i == numBins - 1) ? maxVal : minVal + (i + 1) * binSize - 1;  // Kraj trenutnog bin-a

        // Brojimo koliko podataka spada u ovaj bin
        int count = std::count_if(data.begin(), data.end(),
            [binStart, binEnd](int val) { return val >= binStart && val <= binEnd; });

        // Ispisujemo opseg bin-a i odgovarajući broj zvezdica
        PrintUtility::print(ColorCode::Default, std::to_string(binStart) + " - " +
                          std::to_string(binEnd) + ": ");
        PrintUtility::printSequence(color, "*", count);  // Ispisivanje zvezdica
        PrintUtility::print(ColorCode::Default, "\n");
    }
}