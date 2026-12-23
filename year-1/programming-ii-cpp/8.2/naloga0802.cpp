#include <iostream>
#include "BitArray.h"

using namespace std;

int main() {
    try {
        // Kreiranje objekta A iz broja 6 (binarno: 110)
        BitArray A(6);
        cout << "A: " << A << endl;

        // Prosirivanje A na duzinu 4, dodavanjem nule sa leve strane (0110)
        A.padToNewSize(4);
        cout << "A (resized): " << A << endl;

        // Kreiranje objekta B direktno iz vektora {1, 0, 1, 1}
        BitArray B({1, 0, 1, 1});
        cout << "B: " << B << endl;

        // Bit-po-bit AND operacija izmedju A i B
        cout << "A & B: " << (A & B) << endl;

        // Bit-po-bit OR operacija
        cout << "A | B: " << (A | B) << endl;

        // Bit-po-bit XOR operacija
        cout << "A ^ B: " << (A ^ B) << endl;

        // Inverzija (NOT) nad A
        cout << "~A: " << (~A) << endl;

        // Bit-po-bit sabiranje A i B
        cout << "A + B: " << (A + B) << endl;

        // Kreiranje objekta C sa neispravnim bitom (2) – baca se izuzetak
        BitArray C({1, 0, 1, 2}); // ovo ce izazvati exception
    } catch (const invalid_argument& e) {
        // Hvatamo i ispisujemo poruku izuzetka
        cout << "Exception: " << e.what() << endl;
    }

    return 0;
}
