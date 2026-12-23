#include "Match.h"
#include "Stadium.h"
#include "Ticket.h"
#include "VipTicket.h"
#include <memory>

// Konstruktor koji kreira mec i automatski generise sve karte
Match::Match(int id, std::string title, std::shared_ptr<Stadium> stadium,
             DateTime dateTime, std::string homeTeam, std::string visitingTeam,
             float basicPrice)
    : id(id), title(title), stadium(stadium), dateTime(dateTime),
      homeTeam(homeTeam), visitingTeam(visitingTeam), basicPrice(basicPrice) {

    // Generisemo obicne karte za sve sektore (osim VIP)
    for (const auto& sector : stadium->getSectors()) {
        for (unsigned int row = 1; row <= stadium->getNumRows(); ++row) {
            for (unsigned int seat = 1; seat <= stadium->getNumSeatsByRow(); ++seat) {
                tickets.push_back(std::make_shared<Ticket>(
                    basicPrice, sector, row, seat, true, this));
            }
        }
    }

    // Generisemo VIP karte za poseban sektor
    std::string vipSector = stadium->getVipSector();
    for (unsigned int row = 1; row <= stadium->getNumRows(); ++row) {
        for (unsigned int seat = 1; seat <= stadium->getNumSeatsByRow(); ++seat) {
            // Dodajemo tekst za parking mesto
            std::string parkingSpot = "VIP_" + std::to_string(row) + "_" + std::to_string(seat);
            tickets.push_back(std::make_shared<VipTicket>(
                basicPrice * 1.5f, vipSector, row, seat, true, parkingSpot, this));
        }
    }
}

// Metoda koja prodaje sledecu dostupnu kartu (obicnu ili VIP)
std::shared_ptr<Ticket> Match::selfTicket(bool vip) {
    for (auto& ticket : tickets) {
        // Proverava da li je karta dostupna i da li odgovara tipu
        if (ticket->isAvailable() &&
            ((vip && ticket->getSector() == stadium->getVipSector()) ||
             (!vip && ticket->getSector() != stadium->getVipSector()))) {
            ticket->setAvailable(false); // Oznaci kartu kao prodata
            return ticket; // Vrati pokazivac na kartu
        }
    }
    return nullptr; // Ako nema dostupnih karata
}
