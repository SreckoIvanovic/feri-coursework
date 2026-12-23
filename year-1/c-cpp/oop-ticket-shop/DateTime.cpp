#include "DateTime.h"
#include <sstream>
#include <iomanip>

// Konstruktor koji postavlja sve vrednosti datuma i vremena
DateTime::DateTime(unsigned int d, unsigned int m, unsigned int y,
                   unsigned int h, unsigned int min, unsigned int s)
    : day(d), month(m), year(y), hour(h), minutes(min), seconds(s) {
    // Proveravamo validnost datuma i vremena
    if (d < 1 || d > 31 || m < 1 || m > 12 || h > 23 || min > 59 || s > 59) {
        // Bacamo izuzetak ako su vrednosti van dozvoljenih granica
        throw InvalidDateTimeException("Neveljaven datum ali ura.");
    }

    // Proveravamo maksimalan broj dana za februar (pretpostavljamo da nema provere za prestupne godine)
    if (m == 2 && d > 29) {
        throw InvalidDateTimeException("Februar ne more imeti vec kot 29 dni.");
    }

    // April, jun, september, novembar imaju maksimalno 30 dana
    if ((m == 4 || m == 6 || m == 9 || m == 11) && d > 30) {
        throw InvalidDateTimeException("Ta mesec ima samo 30 dni.");
    }
}
