#include "TicketShop.h"
#include "Match.h"
#include "Ticket.h"  // Ukljucujemo da bismo mogli raditi sa Ticket pokazivacima
#include "InvalidFileException.h"
#include <fstream>
#include <sstream>
#include <map>

// Kreira novu utakmicu i dodaje je u listu meceva
void TicketShop::CreateMatch(int id, float basicPrice, std::string title,
                            std::shared_ptr<Stadium> stadium, DateTime dateTime,
                            std::string homeTeam, std::string visitingTeam) {
    matches.push_back(std::make_shared<Match>(id, title, stadium, dateTime,
                                              homeTeam, visitingTeam, basicPrice));
}

// Prodaje kartu za utakmicu sa zadatim ID-jem; ako je vip==true, trazi VIP kartu
std::shared_ptr<Ticket> TicketShop::selfTicket(int idMatch, bool vip) {
    for (auto& match : matches) {
        if (match->getId() == idMatch) {
            return match->selfTicket(vip);
        }
    }
    return nullptr; // Ako ne nadje mec, vraca nullptr
}

// Ucitava kartu iz fajla i pronalazi je u sistemu
std::shared_ptr<Ticket> TicketShop::findTicketFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        // Ako fajl ne postoji, baca izuzetak
        throw InvalidFileException("Datoteka ne obstaja: " + filename);
    }

    // Cuvamo podatke iz fajla kao key-value parove
    std::map<std::string, std::string> data;
    std::string line;
    while (std::getline(file, line)) {
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 2); // Preskace ": "
            data[key] = value;
        }
    }

    try {
        // Parsiramo obavezne podatke iz mape
        int matchId = std::stoi(data["Match ID"]);
        std::string sector = data["Sector"];
        unsigned int row = std::stoul(data["Row"]);
        unsigned int seat = std::stoul(data["Seat"]);

        // Trazimo utakmicu sa tim ID-jem
        for (auto& match : matches) {
            if (match->getId() == matchId) {
                // Trazimo kartu sa zadatim sektorom, redom i mestom
                for (auto& ticket : match->getTickets()) {
                    if (ticket->getSector() == sector &&
                        ticket->getRow() == row &&
                        ticket->getSeat() == seat) {
                        return ticket; // Vracamo ako je pronadjena
                    }
                }
                throw InvalidFileException("Vstopnica ne obstaja."); // Karta nije pronadjena
            }
        }
        throw InvalidFileException("Tekma ne obstaja."); // Mec nije pronadjen
    } catch (...) {
        throw InvalidFileException("Neveljavna datoteka."); // Neuspesno parsiranje
    }
}
