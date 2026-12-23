#include "VerticalBarGraph.h"
#include <iostream>
#include <iomanip>

// Konstruktor koji poziva konstruktor bazne klase
VerticalBarGraph::VerticalBarGraph(const std::string& title, const std::vector<int>& data)
    : Graph(title, data) {}

// Funkcija za prikaz vertikalnog grafa
void VerticalBarGraph::show(ColorCode color) const {
    if (data.empty()) return;

    int maxVal = getMaxValue(); // Najveća vrednost određuje visinu grafa

    PrintUtility::print(color, title + "\n");
    // Prikaz indeksa ispod grafa
    for (size_t i = 0; i < data.size(); ++i) {
        PrintUtility::print(ColorCode::Default, std::to_string(i) + " ");
    }
    PrintUtility::print(ColorCode::Default, "\n");

    // Ispisujemo stubce red po red (od 1 do maxVal)
    for (int level = 1; level <= maxVal; ++level) {
        for (size_t i = 0; i < data.size(); ++i) {
            if (data[i] >= level) {
                PrintUtility::print(color, "* ");
            } else {
                PrintUtility::print(ColorCode::Default, "  ");
            }
        }
        PrintUtility::print(ColorCode::Default, "\n");
    }
}
