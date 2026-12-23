#ifndef VIPTICKET_H
#define VIPTICKET_H

#include "Ticket.h"

// Klasa koja predstavlja VIP kartu, nasledjuje klasu Ticket
class VipTicket final : public Ticket {
    std::string parkingSpot; // Informacija o rezervisanom parking mestu

public:
    // Konstruktor koji prima sve podatke i prosledjuje ih baznoj klasi Ticket
    // Dodatno postavlja i parking mesto
    VipTicket(float price, std::string sector, unsigned int row,
              unsigned int seat, bool available, std::string parkingSpot,
              Match* match);

    // Nadjacava toString() iz Ticket kako bi dodala i parking mesto
    std::string toString() const override;
};

#endif