#ifndef STADIUM_H
#define STADIUM_H

#include <vector>
#include <string>

// Klasa koja predstavlja stadion na kojem se odrzava mec
class Stadium {
private:
    std::string name;
    std::vector<std::string> sectors;
    std::string vipSector;
    unsigned int numRows;
    unsigned int numSeatsByRow;

public:
    // Konstruktor koji postavlja sve vrednosti stadiona
    Stadium(std::string name, std::vector<std::string> sectors,
            std::string vipSector, unsigned int numRows,
            unsigned int numSeatsByRow);

    // Metode za pristup podacima (getteri)
    std::string getName() const { return name; }
    std::vector<std::string> getSectors() const { return sectors; }
    std::string getVipSector() const { return vipSector; }
    unsigned int getNumRows() const { return numRows; }
    unsigned int getNumSeatsByRow() const { return numSeatsByRow; }
};

#endif