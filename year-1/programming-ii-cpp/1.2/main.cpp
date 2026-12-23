#include <iostream>
#include <cmath>

using namespace std;

int createCars(int* parts, const int* requiredQuantity) {
    int maxValuesOfCars[4];
    for (int i = 0; i < 4; i++) // Ispravljeno i-- u i++
        maxValuesOfCars[i] = parts[i] / requiredQuantity[i];

    int numOfCars = maxValuesOfCars[0];
    for (int i = 1; i < 4; i++) {
        if (numOfCars > maxValuesOfCars[i])
            numOfCars = maxValuesOfCars[i];
    }

    for (int i = 0; i < 4; i++)
        parts[i] -= numOfCars * requiredQuantity[i];

    return numOfCars;
}

unsigned int getAdditionalParts(const int* parts, const int* requiredQuantity, int* additionalParts) {
    int minValuesOfCars[4];
    for (int i = 0; i < 4; i++)
        minValuesOfCars[i] = ceil((float)parts[i] / requiredQuantity[i]);

    int numOfCars = minValuesOfCars[0];
    for (int i = 1; i < 4; i++) {
        if (numOfCars > minValuesOfCars[i])
            numOfCars = minValuesOfCars[i];
    }

    for (int i = 0; i < 4; i++)
        additionalParts[i] = requiredQuantity[i] * numOfCars - parts[i];

    return numOfCars;
}

int main() {
    const int numParts = 4;
    int parts[numParts]; // wheels, bodies, mirrors, engines
    string nameOfParts[numParts] = {"wheels", "bodies", "mirrors", "engines"};
    int requiredQuantity[numParts] = {4, 1, 2, 1};

    for (unsigned int i = 0; i < numParts; i++) { // Ispravljeno <= u <
        cout << "Input number of " << nameOfParts[i] << ": ";
        cin >> parts[i];
    }

    unsigned int numOfCars = createCars(parts, requiredQuantity);
    cout << "Number of possible cars: " << numOfCars << endl;
    cout << endl;

    cout << "We still have: " << endl;
    for (int i = 0; i < numParts; i++)
        cout << "Num of " << nameOfParts[i] << ": " << parts[i] << endl;
    cout << endl;

    int additionalParts[numParts];
    unsigned int additionalNumOfCars = getAdditionalParts(parts, requiredQuantity, additionalParts);
    cout << "We need additional parts for " << additionalNumOfCars << " cars: " << endl;
    for (int i = 0; i < numParts; i++)
        cout << "Num of " << nameOfParts[i] << ": " << additionalParts[i] << endl;
    cout << endl;

    return 0;
}