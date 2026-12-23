#include <iostream>
#include "Histogram.h"
#include "PrintUtility.h"
#include "VerticalBarGraph.h"
using namespace std::string_literals;

int main() {
    // Omogućavanje UTF-8 kodiranja u Windows konzoli
    system(("chcp "s + std::to_string(65001)).c_str());

    // Kreiranje uzoraka podataka za histogram
    std::vector<int> data1 = {5, 6, 10, 20, 16, 18, 9, 11, 12, 7, 7, 13};
    std::vector<int> data2 = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::vector<int> data3 = {15, 25, 35, 45, 55, 65, 75, 85, 95};
    std::vector<int> data4 = {5, 6, 10, 2};
    VerticalBarGraph vertical("Vertical bars", data4);
    std::cout << "\n";
    vertical.show(ColorCode::Green);

    // Kreiranje histograma sa različitim podacima i brojem kolona
    Histogram hist1("Histogram of results", data1, 3); // Histogram sa 3 kolone
    //Histogram hist2("Simple distribution", data2, 5);  // Histogram sa 5 kolona
    //Histogram hist3("Wide range values", data3, 4);    // Histogram sa 4 kolone

    // Prikazivanje histograma sa različitim bojama
    hist1.show(ColorCode::Green);
    std::cout << "\n";
   // hist2.show(ColorCode::Blue);
    std::cout << "\n";
   // hist3.show(ColorCode::Red);
    return 0;
}