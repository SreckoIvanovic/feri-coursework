#include <iostream>
#include "TicketShop.h"
#include "Stadium.h"
#include "DateTime.h"
#include "InvalidFileException.h"
#include "InvalidDateTimeException.h"

int main() {
    try {
        // Kreiramo stadion sa dva sektora (A i B) i VIP sektorom
        std::vector<std::string> sectors = {"A", "B"};
        auto stadium = std::make_shared<Stadium>("Arena FERI", sectors, "VIP", 10, 20);

        // Kreiramo datum i vreme za utakmicu (moze baciti izuzetak)
        DateTime date(13, 6, 2025, 18, 0, 0);

        // Kreiramo prodavnicu karata
        TicketShop shop;
        shop.CreateMatch(1, 15.0f, "Finale FERI", stadium, date, "RIT", "ITK");
        shop.CreateMatch(2, 20.0f, "Polfinale", stadium, date, "ITK", "RIT");

        // Vektor za cuvanje prodatih karata
        std::vector<std::shared_ptr<Ticket>> soldTickets;

        // Prodajemo 3 obicne karte
        for (int i = 0; i < 3; ++i) {
            auto ticket = shop.selfTicket(1, false);
            if (ticket) {
                soldTickets.push_back(ticket);
                ticket->saveTicketToFile(); // Snimamo kartu u fajl
            }
        }

        // Prodajemo 2 VIP karte
        for (int i = 0; i < 2; ++i) {
            auto ticket = shop.selfTicket(1, true);
            if (ticket) {
                soldTickets.push_back(ticket);
                ticket->saveTicketToFile(); // Snimamo kartu u fajl
            }
        }

        // Proveravamo postojanje obicne karte iz fajla
        try {
            auto t1 = shop.findTicketFromFile("ticket_1_A_1_1.txt");
            if (t1) {
                std::cout << "Najdena navadna vstopnica:\n" << t1->toString() << std::endl;
            }
        } catch (const std::exception& e) {
            std::cerr << "Napaka: " << e.what() << std::endl;
        }

        // Proveravamo postojanje VIP karte iz fajla

            auto t2 = shop.findTicketFromFile("ticket_1_VIP_1_1.txt");
            if (t2) {
                std::cout << "Najdena VIP vstopnica:\n" << t2->toString() << std::endl;
            }


    } catch (const std::exception& e) {
            std::cerr << "Napaka: " << e.what() << std::endl;
    } catch (const InvalidDateTimeException& ex) {
        // Hvatamo izuzetak ako je datum ili vreme neispravno
        std::cerr << "Napaka pri kreiranju datuma: " << ex.what() << std::endl;
    }

    // Test primer za nevalidan datum
    try {
        DateTime invalidDate(32, 1, 2025, 12, 0, 0); // Januar nema 32 dana
    } catch (const InvalidDateTimeException& ex) {
        std::cerr << "Ujet InvalidDateTimeException: " << ex.what() << std::endl;
    }
    return 0;
}