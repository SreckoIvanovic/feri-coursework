#include <iostream>
#include "SparseMatrix2D.h"
using namespace std;
int main() {
    try {
        // INT MATRICA
        SparseMatrix2D<int> m1(3, 3, 0);
        SparseMatrix2D<int> m2(3, 3, 0);

        m1.set(0, 0, 1);
        m1.set(1, 1, 2);
        m2.set(0, 0, 4);


        auto mSum = sumMatrix(m1, m2);
        cout << "Suma int matrike:\n";
        for (const auto& el : mSum.getElements()) {
            cout << "(" << el.getX() << "," << el.getY() << ") = " << el.getValue() << "\n";
        }

        cout << "\n";

        // POINT MATRICA
        SparseMatrix2D<Point> p1(2, 2, Point(0, 0));
        SparseMatrix2D<Point> p2(2, 2, Point(0, 0));
        p1.set(0, 0, Point(1, 2));
        p2.set(0, 0, Point(3, 4));
        p2.set(1, 1, Point(5, 6));

        auto pSum = sumMatrix(p1, p2);
        cout << "Suma Point matrike:\n";
        for (const auto& el : pSum.getElements()) {
            cout << "(" << el.getX() << "," << el.getY() << ") = " << el.getValue() << "\n";
        }

    } catch (const std::exception& e) {
        std::cerr << "Greska: " << e.what() << std::endl;
    }

    return 0;
}