#ifndef TICKETSHOP_H
#define TICKETSHOP_H

#include <vector>
#include <memory>
#include "Match.h"

// Klasa koja predstavlja prodavnicu karata
class TicketShop {
private:
    // Lista svih meceva koji su dostupni u sistemu
    std::vector<std::shared_ptr<Match>> matches;

public:
    // Dodaje novi mec u sistem sa svim potrebnim informacijama
    void CreateMatch(int id, float basicPrice, std::string title,
                     std::shared_ptr<Stadium> stadium, DateTime dateTime,
                     std::string homeTeam, std::string visitingTeam);

    // Vraca sledecu dostupnu kartu za dati mec; ako je vip==true trazi VIP kartu
    std::shared_ptr<Ticket> selfTicket(int idMatch, bool vip = false);

    // Ucitava kartu iz fajla i pronalazi odgovarajucu kartu u listi meceva
    std::shared_ptr<Ticket> findTicketFromFile(const std::string& filename);
};

#endif
