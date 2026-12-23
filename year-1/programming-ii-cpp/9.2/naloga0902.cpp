#include "printer.h"

int main() {
    Printer printer;

    // Dodavanje razlicitih tipova podataka u red
    printer.add("First job to print");
    printer.add(123123);
    printer.add(std::vector<int>{12, 45});
    printer.add(std::vector<std::string>{"prog", "prog2"});
    printer.add("ok");
    printer.add("xy");
    printer.add("yes");

    // Demonstracija: broj elemenata koji sadrze 'o'
    int countWithO = printer.countIf([](const std::string& s) {
        return s.find('o') != std::string::npos;
    });
    std::cout << "\nBroj elemenata koji sadrze slovo 'o': " << countWithO << std::endl;

    // Demonstracija: broj svih elemenata (bez uslova)
    int totalCount = printer.countIf();
    std::cout << "Ukupan broj elemenata: " << totalCount << std::endl;

    // Uklanjanje svih stringova koji imaju manje od 3 znaka
    printer.remove([](const std::string& s) {
        return s.size() < 3;
    });

    // Uklanjanje svih stringova koji se nalaze u definisanom vektoru
    std::vector<std::string> vec = {"prog", "prog2"};
    printer.remove([&vec](const std::string& s) {
        return std::find(vec.begin(), vec.end(), s) != vec.end();
    });

    // Sortiranje elemenata po duzini stringa (od najkraceg ka najduzem)
    printer.sort([](const std::string& a, const std::string& b) {
        return a.size() < b.size();
    });

    // Pretvori sve stringove u mala slova
    printer.toLowerAll();

    // Provera i korekcija: ako string pocinje malim slovom, pretvori ga u veliko
    printer.checkAndCorrect(
        [](const std::string& s) {
            return !s.empty() && std::isalpha(s[0]) && std::islower(s[0]);
        },
        [](const std::string& s) {
            std::string result = s;
            result[0] = std::toupper(result[0]);
            return result;
        }
    );

    // Ispisi sve elemente koji sadrze rec "first"
    printer.printContaining("first");

    // Demonstracija dodatne metode: brisanje svih stringova koji sadrze cifru
    printer.clearIf([](const std::string& s) {
        return std::any_of(s.begin(), s.end(), ::isdigit);
    });

    // Demonstracija dodatne metode: ispis svakog stringa prefiksiran sa ">"
    std::cout << "\nElementi (forEach):" << std::endl;
    printer.forEach([](const std::string& s) {
        std::cout << "> " << s << std::endl;
    });

    // Zavrsni ispis i brisanje reda
    std::cout << "--- Finalni ispis i ciscenje ---\n";
    printer.print();

    return 0;
}