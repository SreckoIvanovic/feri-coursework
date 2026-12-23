#ifndef PRINTER_H
#define PRINTER_H

#include <iostream>
#include <vector>
#include <string>
#include <functional>
#include <sstream>
#include <algorithm>
#include <cctype>

// Klasa Printer upravlja redom zadataka koji se cuvaju kao stringovi
class Printer {
private:
    std::vector<std::string> queue; // red elemenata (stringova)

    // Pomocna sablonska funkcija za pretvaranje bilo kog tipa u string
    template<typename T>
    std::string toStringHelper(const T& value) {
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }

public:
    // Vraca sve elemente reda kao jedan string, svaki u posebnom redu
    std::string toString() const {
        std::ostringstream oss;
        for (const auto& job : queue) {
            oss << job << "\n";
        }
        return oss.str();
    }

    // Ispisuje sadrzaj reda i zatim ga brise
    void print() {
        std::cout << toString();
        queue.clear();
    }

    // Dodaje jedan element bilo kog tipa u red
    template<typename T>
    void add(const T& value) {
        queue.push_back(toStringHelper(value));
    }

    // Dodaje sve elemente iz vektora u red
    template<typename T>
    void add(const std::vector<T>& values) {
        for (const auto& item : values) {
            queue.push_back(toStringHelper(item));
        }
    }

    // Uklanja sve elemente koji zadovoljavaju uslov zadat funkcijom
    void remove(std::function<bool(const std::string&)> predicate) {
        std::vector<std::string> newQueue;
        for (const auto& item : queue) {
            if (!predicate(item)) newQueue.push_back(item);
        }
        queue = std::move(newQueue);
    }

    // Sortira elemente reda prema funkciji za poredjenje
    void sort(std::function<bool(const std::string&, const std::string&)> comparator) {
        for (size_t i = 0; i < queue.size(); ++i) {
            for (size_t j = i + 1; j < queue.size(); ++j) {
                if (comparator(queue[j], queue[i])) {
                    std::swap(queue[i], queue[j]);
                }
            }
        }
    }

    // Proverava da li element treba da se popravi i ako treba, primenjuje funkciju za ispravku
    void checkAndCorrect(std::function<bool(const std::string&)> needsCorrection,
                         std::function<std::string(const std::string&)> corrector) {
        for (auto& item : queue) {
            if (needsCorrection(item)) {
                item = corrector(item);
            }
        }
    }

    // Pretvara sve stringove u mala slova
    void toLowerAll() {
        for (auto& item : queue) {
            std::transform(item.begin(), item.end(), item.begin(), [](unsigned char c) {
                return std::tolower(c);
            });
        }
    }

    // Ispisuje sve elemente koji sadrze dati podstring
    void printContaining(const std::string& substring) const {
        for (const auto& item : queue) {
            if (item.find(substring) != std::string::npos) {
                std::cout << item << std::endl;
            }
        }
    }
};

#endif // PRINTER_H