#ifndef VERTICALBARGRAPH_H
#define VERTICALBARGRAPH_H

#include "Graph.h"
#include "PrintUtility.h"

// Klasa VerticalBarGraph nasleđuje Graph i prikazuje vertikalni stubasti grafikon
class VerticalBarGraph : public Graph {
public:
    // Konstruktor koji inicijalizuje naslov i podatke grafa
    VerticalBarGraph(const std::string& title, const std::vector<int>& data);

    // Implementacija funkcije show koja prikazuje vertikalni graf
    void show(ColorCode color) const override;
};

#endif // VERTICALBARGRAPH_H
