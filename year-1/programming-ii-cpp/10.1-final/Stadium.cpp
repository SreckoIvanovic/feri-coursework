#include "Stadium.h"

// Konstruktor koji postavlja sve vrednosti pri kreiranju stadiona
Stadium::Stadium(std::string name, std::vector<std::string> sectors,
                 std::string vipSector, unsigned int numRows,
                 unsigned int numSeatsByRow)
    : name(name), sectors(sectors), vipSector(vipSector),
      numRows(numRows), numSeatsByRow(numSeatsByRow) {}
