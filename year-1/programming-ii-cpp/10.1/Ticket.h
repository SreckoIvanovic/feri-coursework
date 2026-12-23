#ifndef TICKET_H
#define TICKET_H

#include <memory>
#include <string>
#include <fstream>

class Match; // Napomena kompilatoru da ce postojati klasa Match

// Osnovna klasa za vstopnice (karte)
class Ticket {
protected:
    float price;             // Cena karte
    std::string sector;      // Sektor na stadionu
    unsigned int row;        // Red u sektoru
    unsigned int seat;       // Sediste u redu
    bool available;          // Da li je karta dostupna
    Match* match;            // Pokazivac na mec kome pripada karta

public:
    // Konstruktor koji postavlja sve vrednosti karte
    Ticket(float price, std::string sector, unsigned int row,
           unsigned int seat, bool available, Match* match);

    // Virtualni destruktor za bezbedno nasledjivanje
    virtual ~Ticket() = default;

    // Onemogucavamo podrazumevani konstruktor, kopiranje i dodelu
    Ticket() = delete;
    Ticket(const Ticket&) = delete;
    Ticket& operator=(const Ticket&) = delete;

    // Getter metode za pristup vrednostima
    float getPrice() const { return price; }
    std::string getSector() const { return sector; }
    unsigned int getRow() const { return row; }
    unsigned int getSeat() const { return seat; }
    bool isAvailable() const { return available; }
    void setAvailable(bool avail) { available = avail; }
    Match* getMatch() const { return match; }

    // Pretvaranje karte u tekstualni zapis
    virtual std::string toString() const;

    // Snimanje karte u fajl - final znaci da je metoda zakljucana za override
    virtual void saveTicketToFile() const final;
};

#endif
