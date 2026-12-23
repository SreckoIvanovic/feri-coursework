#include <iostream>
using namespace std;
#include "Complex.h" // ukljucivanje fajla sa implementacijom sablonskog razreda Complex

int main() {
    // Kreiranje kompleksnog broja a sa realnim delom 1 i imaginarni 2
    Complex<int> a(1, 2);

    // Kreiranje kompleksnog broja b sa realnim delom 5 i imaginarni -2
    Complex<int> b(5, -2);

    // Ispis broja a u formatu x+yi
    cout << "a = " << a << endl;

    // Ispis broja b
    cout << "b = " << b << endl;

    // Ispis modula (apsolutne vrednosti) broja a
    cout << "Modulus from a is " << std::to_string(a.modulus()) << endl;

    // Ispis rezultata sabiranja a i b
    cout << "a + b = " << a + b << endl;

    // Ispis rezultata mnozenja a i b
    cout << "a * b = " << a * b << endl;

    // Ispis rezultata oduzimanja a i b
    cout << "a - b = " << a - b << endl;


    // Postfiksno povecanje a (prvo ispise staru vrednost, pa poveca)
    cout << "a++ " << a++ << endl;

    // Prefiksno povecanje a (povecava pa ispise novu vrednost)
    cout << "++a " << ++a << endl;

    return 0;
}
