#include <iostream>
#include "Fuel.h"
#include "FileNotFoundException.h"
using namespace std;

template <typename T>
float avgPricePerLiter(T arg){
    return arg;
}

template <typename... Args>
float avgPricePerLiter(int n, Args... args){
    float sum = 0;
    sum += avgPricePerLiter(args...);

    return sum/n;
}

bool ascendingPricesPerLiter(const Fuel& refuel1, const Fuel& refuel2){
    return refuel1.getPricePerLiter() > refuel2.getPricePerLiter();
}

bool descendingPricesPerLiter(const Fuel& refuel1, const Fuel& refuel2){
    return refuel1.getPricePerLiter() < refuel2.getPricePerLiter();
}

int main() {
    vector<Fuel> test;

    try {
        test = Fuel::loadFromFile("fuel.csv");
    }
    catch(FileNotFoundException &ex) {
        cout << ex.what() << endl;
    }

    for(int i = 0; i < test.size(); i++)
        cout << test[i].toString() << endl;

    Fuel::SortRefuels(test, descendingPricesPerLiter);

    return 0;
}
