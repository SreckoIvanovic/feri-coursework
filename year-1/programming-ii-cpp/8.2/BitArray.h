#ifndef BITARRAY_H
#define BITARRAY_H

#include <iostream>
#include <vector>
#include <stdexcept>
#include <algorithm>

// Razred BitArray predstavlja niz bitova (0 ili 1)
class BitArray {
private:
    std::vector<unsigned char> bits; // vektor koji cuva bitove

public:
    // Konstruktor koji prima vektor bitova
    // Ako se u vektoru nalazi vrednost razlicita od 0 ili 1, baca se izuzetak
    BitArray(std::vector<unsigned char> bits) {
        for (auto b : bits) {
            if (b != 0 && b != 1)
                throw std::invalid_argument("BitArray can only contain 0 or 1.");
        }
        this->bits = bits;
    }

    // Konstruktor koji prima ceo broj i pretvara ga u niz bitova
    // Na primer, broj 6 postaje vektor {1, 1, 0}
    BitArray(unsigned int num) {
        if (num == 0) {
            bits.push_back(0);
        } else {
            while (num > 0) {
                bits.insert(bits.begin(), num % 2); // dodajemo bitove s leva
                num /= 2;
            }
        }
    }

    // Metoda koja prosiruje niz bitova do zadate duzine dodavanjem nula sa leve strane
    // Ako je nova velicina manja od trenutne, baca se izuzetak
    void padToNewSize(unsigned int newSize) {
        if (newSize < bits.size()) {
            throw std::invalid_argument("New size must be greater than or equal to current size.");
        }
        while (bits.size() < newSize) {
            bits.insert(bits.begin(), 0); // dodaj nulu na pocetak
        }
    }

    // Prijateljska funkcija koja ispisuje niz bitova
    friend std::ostream& operator<<(std::ostream& os, const BitArray& ba) {
        for (unsigned char b : ba.bits)
            os << static_cast<int>(b);
        return os;
    }

    // Operator AND (&) – vraca novi BitArray kao rezultat bit-po-bit AND operacije
    // Ako nizovi nisu iste duzine, baca se izuzetak
    BitArray operator&(const BitArray& other) const {
        if (bits.size() != other.bits.size())
            throw std::invalid_argument("Bit arrays must be of same size for AND.");
        std::vector<unsigned char> result;
        for (size_t i = 0; i < bits.size(); ++i)
            result.push_back(bits[i] & other.bits[i]);
        return BitArray(result);
    }

    // Operator OR (|) – vraca novi BitArray kao rezultat bit-po-bit OR operacije
    BitArray operator|(const BitArray& other) const {
        if (bits.size() != other.bits.size())
            throw std::invalid_argument("Bit arrays must be of same size for OR.");
        std::vector<unsigned char> result;
        for (size_t i = 0; i < bits.size(); ++i)
            result.push_back(bits[i] | other.bits[i]);
        return BitArray(result);
    }

    // Operator XOR (^) – vraca novi BitArray kao rezultat bit-po-bit XOR operacije
    BitArray operator^(const BitArray& other) const {
        if (bits.size() != other.bits.size())
            throw std::invalid_argument("Bit arrays must be of same size for XOR.");
        std::vector<unsigned char> result;
        for (size_t i = 0; i < bits.size(); ++i)
            result.push_back(bits[i] ^ other.bits[i]);
        return BitArray(result);
    }

    // Operator NOT (~) – vraca novi BitArray sa invertovanim bitovima
    BitArray operator~() const {
        std::vector<unsigned char> result;
        for (unsigned char b : bits)
            result.push_back(b == 0 ? 1 : 0); // 0 postaje 1, 1 postaje 0
        return BitArray(result);
    }

    // Operator sabiranja (+) – binarno sabiranje sa prenosom
    BitArray operator+(const BitArray& other) const {
        // Kopije nizova koje cemo izjednaciti po duzini
        std::vector<unsigned char> a = bits;
        std::vector<unsigned char> b = other.bits;

        // Poravnaj duzine nizova dodavanjem nula s leva
        size_t maxSize = std::max(a.size(), b.size());
        while (a.size() < maxSize) a.insert(a.begin(), 0);
        while (b.size() < maxSize) b.insert(b.begin(), 0);

        std::vector<unsigned char> result;
        unsigned char carry = 0;

        // Sabiranje od pozadi ka pocetku
        for (int i = static_cast<int>(maxSize) - 1; i >= 0; --i) {
            unsigned char sum = a[i] + b[i] + carry;
            result.insert(result.begin(), sum % 2);  // trenutni bit
            carry = sum / 2;                         // prenos
        }

        // Ako je ostao prenos, dodaj ga na pocetak
        if (carry)
            result.insert(result.begin(), 1);

        return BitArray(result);
    }
};

#endif // BITARRAY_H
