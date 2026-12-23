#include "VipTicket.h"

// Konstruktor koji poziva konstruktor bazne klase Ticket
// i dodatno postavlja parking mesto za VIP kartu
VipTicket::VipTicket(float price, std::string sector, unsigned int row,
                     unsigned int seat, bool available, std::string parkingSpot,
                     Match* match)
    : Ticket(price, sector, row, seat, available, match),
      parkingSpot(parkingSpot) {}

// Pretvara sve podatke VIP karte u tekstualni format
// Poziva toString() iz Ticket, pa dodaje parking mesto
std::string VipTicket::toString() const {
    return Ticket::toString() + "\nParking Spot: " + parkingSpot;
}