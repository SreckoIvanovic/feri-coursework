#include "Ticket.h"
#include "Match.h"
#include "Stadium.h"
#include "DateTime.h"
#include <fstream>
#include <sstream>
#include <iomanip>

// Konstruktor koji postavlja sve podatke o karti
Ticket::Ticket(float price, std::string sector, unsigned int row,
               unsigned int seat, bool available, Match* match)
    : price(price), sector(sector), row(row), seat(seat),
      available(available), match(match) {}

// Metoda koja pretvara sve podatke o karti u tekstualni prikaz
std::string Ticket::toString() const {
    std::ostringstream oss;
    // Prikaz svih informacija o mecu i karti
    oss << "Match ID: " << match->getId() << "\n"
        << "Title: " << match->getTitle() << "\n"
        << "Stadium: " << match->getStadium()->getName() << "\n"
        << "DateTime: " << match->getDateTime().toString() << "\n"
        << "Playing: " << match->getHomeTeam() << " vs " << match->getVisitingTeam() << "\n"
        << "Sector: " << sector << "\n"
        << "Row: " << row << "\n"
        << "Seat: " << seat << "\n"
        << "Price: " << std::fixed << std::setprecision(2) << price << " EUR";
    return oss.str();
}

// Metoda koja snima kartu u tekstualni fajl
void Ticket::saveTicketToFile() const {
    // Pravimo naziv fajla po formatu: ticket_<MatchID>_<Sector>_<Row>_<Seat>.txt
    std::string filename = "ticket_" + std::to_string(match->getId()) + "_"
                         + sector + "_" + std::to_string(row)
                         + "_" + std::to_string(seat) + ".txt";

    // Otvaramo fajl i upisujemo tekstualni prikaz karte
    std::ofstream file(filename);
    if (file) {
        file << toString();
    } else {
        // Ako fajl ne moze da se otvori, bacamo izuzetak
        throw std::runtime_error("Napaka pri shranjevanju vstopnice.");
    }
    file.close();
}
