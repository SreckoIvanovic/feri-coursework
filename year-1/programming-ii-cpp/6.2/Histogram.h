#ifndef HISTOGRAM_H
#define HISTOGRAM_H

#include "Graph.h"
#include "PrintUtility.h"

// Klasa Histogram nasleđuje klasu Graph i omogućava prikazivanje histograma
class Histogram : public Graph {
private:
    int numBins;  // Broj binova za histogram (kako su podaci podeljeni u grupama)

public:
    // Konstruktor za inicijalizaciju histograma sa naslovom, podacima i brojem binova
    Histogram(const std::string &title, const std::vector<int> &data, int numBins);

    // Funkcija za ispisivanje histograma sa bojom koristeći PrintUtility
    void show(ColorCode color) const override;

    // Getter i setter za broj binova
    int getNumBins() const { return numBins; }
    void setNumBins(int bins) { numBins = bins; }
};

#endif // HISTOGRAM_H