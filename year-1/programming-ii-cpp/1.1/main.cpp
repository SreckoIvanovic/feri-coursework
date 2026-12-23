#include <iostream>
#include <string>
#include <random>
using namespace std;

const unsigned int numOfStrings = 20;

void menu() {
    cout << "============================" << endl;
    cout << "=========== MENU ==========" << endl;
    cout << "============================" << endl;
    cout << "1 ... GENERATE RANDOM STRINGS" << endl;
    cout << "2 ... PRINT STRINGS" << endl;
    cout << "3 ... SORT STRINGS" << endl;
    cout << "4 ... PRINT STRINGS CONTAINING 'a'" << endl;
    cout << "5 ... CALCULATE AVERAGE STRING LENGTH" << endl;
    cout << "6 ... PRINT STRINGS LONGER THAN INPUT STRING" << endl;
    cout << "0 ... EXIT" << endl;
    cout << "============================" << endl;
    cout << "Select: ";
}

string generateRandomString(int minLength, int maxLength) {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> lengthDist(minLength, maxLength);
    uniform_int_distribution<char> charDist('a', 'z');

    int length = lengthDist(gen);
    string str;
    for (int i = 0; i < length; i++) {
        str += charDist(gen);
    }
    return str;
}
//Generise random stringove
void fillArray(string* array, const unsigned int size) {
    for (unsigned int i = 0; i < size; i++) {
        array[i] = generateRandomString(5, 10);
    }
}
//Stampa niz stringova
void printArray(const string* array, const unsigned int size) {
    for (unsigned int i = 0; i < size; i++) {
        cout << array[i] << endl;
    }
}
//Sortira se pomocu bubble sort
void sortArray(string* array, const unsigned int size) {
    for (unsigned int i = 0; i < size - 1; i++) {
        for (unsigned int j = i + 1; j < size; j++) {
            if (array[i] > array[j]) {
                string temp = array[i];
                array[i] = array[j];
                array[j] = temp;
            }
        }
    }
}
//Vraca stringove koji sadrze a
void printStringsContainingA(const string* array, const unsigned int size) {
    for (unsigned int i = 0; i < size; i++) {
        for (char c : array[i]) {
            if (c == 'a') {
                cout << array[i] << endl;
                break;
            }
        }
    }
}
//Vraca prosjecnu duzinu stringa
double calculateAverageLength(const string* array, const unsigned int size) {
    int totalLength = 0;
    for (unsigned int i = 0; i < size; i++) {
        totalLength += array[i].length();
    }
    return (double)totalLength / size;
}
//Vraca stringove vece od unesenog stringa
void longerThanString(string inputString, const string* array, const unsigned int size) {
    cout << "Strings longer than '" << inputString << "':" << endl;
    for (unsigned int i = 0; i < size; i++) {
        if (array[i].length() > inputString.length()) {
            cout << array[i] << endl;
        }
    }
}

int main() {
    string* strings = new string[numOfStrings];
    bool running = true;
    int selection;
    string inputString;
    do {
        menu();
        cin >> selection;

        switch (selection) {
            case 1:
                fillArray(strings, numOfStrings);
                cout << "Strings generated!" << endl;
                break;
            case 2:
                printArray(strings, numOfStrings);
                break;
            case 3:
                sortArray(strings, numOfStrings);
                cout << "Strings sorted!" << endl;
                break;
            case 4:
                printStringsContainingA(strings, numOfStrings);
                break;
            case 5:
                cout << "Average string length: " << calculateAverageLength(strings, numOfStrings) << endl;
                break;
            case 6:

            cout << "Enter a string: ";
            cin >> inputString;
                longerThanString(inputString,strings, numOfStrings);
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Wrong selection!" << endl;
                break;
        }
        cout << endl;
    } while (running);

    delete[] strings;
    return 0;
}