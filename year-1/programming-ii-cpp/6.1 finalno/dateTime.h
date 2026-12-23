#ifndef DATETIME_H
#define DATETIME_H

#include <string>
#include <iomanip>
#include <sstream>
#include <chrono>

using namespace std;

// Klasa koja predstavlja datum i vreme
class DateTime
{
private:
    // Privatni podaci o datumu i vremenu
    unsigned int day;      // Dan u mesecu
    unsigned int month;    // Mesec u godini
    unsigned int year;     // Godina
    unsigned int hour;     // Sat u danu
    unsigned int minutes;  // Minuti
    unsigned int seconds;  // Sekunde

    // Staticki podatak o vremenskoj zoni (UTC pomeraj)
    static int timeZone;

    // Funkcija proverava da li su svi parametri validni
    static bool isValidDateTime(unsigned int day, unsigned int month, unsigned int year,
                                unsigned int hour, unsigned int minutes, unsigned int seconds);

public:
    // Konstruktor sa svim parametrima
    DateTime(unsigned int day, unsigned int month, unsigned int year,
             unsigned int hour, unsigned int minutes, unsigned int seconds);

    // Vraca datum i vreme kao formatiran string
    string toString() const;

    // Proverava validnost datuma i vremena
    static bool isValid(unsigned int day, unsigned int month, unsigned int year,
                        unsigned int hour, unsigned int minutes, unsigned int seconds);

    // Parsira string u formatu "DD.MM.YYYY" i vraca DateTime objekat
    static DateTime parse(string date);

    // Vraca trenutno sistemsko vreme
    static DateTime getCurrentDateTime();

    // Vraca vrednost vremenske zone
    static int getTimeZone();

    // Postavlja novu vremensku zonu ako je dozvoljena
    static void setTimeZone(int newTimeZone);
};

#endif