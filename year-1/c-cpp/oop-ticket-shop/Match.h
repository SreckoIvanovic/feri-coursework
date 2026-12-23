#ifndef MATCH_H
#define MATCH_H

#include <vector>
#include <memory>
#include "Stadium.h"
#include "DateTime.h"
#include "Ticket.h"

// Klasa koja predstavlja jedan fudbalski mec
class Match {
private:
    int id;                         // Jedinstveni identifikator meca
    std::string title;              // Naslov meca
    std::shared_ptr<Stadium> stadium; // Pokazivac na stadion gde se igra mec
    DateTime dateTime;              // Datum i vreme meca
    std::string homeTeam;           // Domaci tim
    std::string visitingTeam;       // Gostujuci tim
    float basicPrice;               // Osnovna cena karte
    std::vector<std::shared_ptr<Ticket>> tickets; // Lista svih karata za ovaj mec

public:
    // Konstruktor koji postavlja sve podatke i automatski generise karte
    Match(int id, std::string title, std::shared_ptr<Stadium> stadium,
          DateTime dateTime, std::string homeTeam, std::string visitingTeam,
          float basicPrice);

    // Getter metode za pristup podacima
    int getId() const { return id; }
    std::string getTitle() const { return title; }
    std::shared_ptr<Stadium> getStadium() const { return stadium; }
    DateTime getDateTime() const { return dateTime; }
    std::string getHomeTeam() const { return homeTeam; }
    std::string getVisitingTeam() const { return visitingTeam; }
    std::vector<std::shared_ptr<Ticket>>& getTickets() { return tickets; }

    // Metoda koja prodaje dostupnu kartu (obicnu ili VIP)
    std::shared_ptr<Ticket> selfTicket(bool vip = false);
};

#endif