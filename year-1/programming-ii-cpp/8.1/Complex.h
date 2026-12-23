#ifndef COMPLEX_H
#define COMPLEX_H

#include <iostream>
#include <cmath>

// Sablonski razred Complex koji predstavlja kompleksan broj
template <typename T>
class Complex {
private:
    T real, imag; // realni i imaginarni deo

public:
    // Konstruktor sa podrazumevanim vrednostima (0 za real i imag)
    Complex(T real = 0, T imag = 0) : real(real), imag(imag) {}

    // Metoda koja vraca modul (apsolutnu vrednost) kompleksnog broja
    int modulus() const {
        return static_cast<int>(std::round(std::sqrt(real * real + imag * imag)));
    }

    // Operator sabiranja dva kompleksna broja
    Complex operator+(const Complex<T>& other) const {
        return Complex(real + other.real, imag + other.imag);
    }

    // Operator oduzimanja dva kompleksna broja
    Complex operator-(const Complex<T>& other) const {
        return Complex(real - other.real, imag - other.imag);
    }

    // Operator mnozenja dva kompleksna broja
    Complex operator*(const Complex<T>& other) const {
        T r = real * other.real - imag * other.imag; // realni deo formule
        T i = real * other.imag + imag * other.real; // imaginarni deo formule
        return Complex(r, i);
    }

    // Prefiksni operator ++: povecava realni i imaginarni deo za 1
    Complex& operator++() {
        ++real;
        ++imag;
        return *this;
    }

    // Postfiksni operator ++: pravi kopiju, pa povecava real i imag
    Complex operator++(int) {
        Complex temp = *this;
        ++(*this);
        return temp;
    }

    // Prijateljska funkcija za ispis kompleksnog broja u formatu a+bi ili a-bi
    friend std::ostream& operator<<(std::ostream& os, const Complex<T>& c) {
        os << c.real;
        if (c.imag >= 0)
            os << "+" << c.imag << "i";
        else
            os << c.imag << "i";
        return os;
    }
};

#endif
