#ifndef DATETIME_H
#define DATETIME_H

#include <string>

// Klasa DateTime za rad sa datumima i vremenom
class DateTime {
private:
    unsigned int day;
    unsigned int month;
    unsigned int year;
    unsigned int hour;     // Sati (0-23)
    unsigned int minutes;  // Minuti (0-59)
    unsigned int seconds;  // Sekunde (0-59)
    static int timeZone;   // Vremenska zona(default 1)

public:
    // Konstruktor klase koji prima datum i vreme
    DateTime(unsigned int day, unsigned int month, unsigned int year,
             unsigned int hour, unsigned int minutes, unsigned int seconds);

    // Staticka metoda koja vraca trenutni datum i vreme
    static DateTime getCurrentDateTime();

    static bool isValid(unsigned int day, unsigned int month, unsigned int year,
                        unsigned int hours, unsigned int minutes, unsigned int seconds);

    // Staticka metoda koja vraca trenutno podesenu vremensku zonu
    static int getTimeZone();

    // Staticka metoda koja postavlja vremensku zonu (dozvoljene vrednosti od -12 do +14)
    static void setTimeZone(int tz);

    // Metoda koja konvertuje datum i vreme u string format
    std::string toString() const;
};

#endif