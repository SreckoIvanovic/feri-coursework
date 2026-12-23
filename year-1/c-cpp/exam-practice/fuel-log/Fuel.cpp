#include "Fuel.h"
#include <sstream>
#include <fstream>
#include <algorithm>
#include "UnparsableDateException.h"
#include "FileNotFoundException.h"

Fuel::Fuel(Date date, unsigned int mileage, float fuelAm, std::string fuelType, float pricePerL) {
    this->date = date;
    this->mileage = mileage;
    this->fuelAmount = fuelAm;
    this->fuelType = fuelType;
    this->pricePerLiter = pricePerL;
}

std::string Fuel::toString() const {
    std::string result = "";
    result += std::to_string(date.getDay()) + "." + std::to_string(date.getMonth()) + "." + std::to_string(date.getYear()) + ","
            + std::to_string(mileage) + "," + std::to_string(fuelAmount) + "," + fuelType + "," + std::to_string(pricePerLiter);

    return result;
}

std::vector<Fuel> Fuel::loadFromFile(const std::string &fileName) {
    std::vector<Fuel> fuelVec;

    std::ifstream file;
    file.open(fileName);

    std::string line;

    if(file.is_open()){
        while(std::getline(file, line)){
            std::string currentVal;
            std::stringstream currentLine(line);
            std::vector<std::string> values;

            while(std::getline(currentLine, currentVal, ',')){
                values.push_back(currentVal);
            }

            Date date;

            try {
                date = Date::GetDateFromString(values[0]);
                unsigned int mileage = stoi(values[1]);
                float fuelAmount = stof(values[2]);
                std::string fuelType = values[3];
                float pricePerLiter = stof(values[4]);

                fuelVec.push_back(Fuel(date, mileage, fuelAmount, fuelType, pricePerLiter));
            }
            catch(UnparseableDateException& ex){
                std::cout << "Error: " << ex.what() << std::endl;
            }
        }
        file.close();
    }
    else{
        throw FileNotFoundException(fileName);
    }

    return fuelVec;
}

void Fuel::saveToFile(const std::vector<Fuel> &athletes, const std::string &fileName) {
    std::ofstream file;
    file.open(fileName);

    if(file.is_open()){
        for(int i = 0; i < athletes.size(); i++){
            file << athletes[i].toString() << "\n";
        }
        file.close();
    }
    else{
        throw FileNotFoundException(fileName);
    }
}

void Fuel::SortRefuels(std::vector<Fuel> &refuels, bool (*c)(const Fuel &, const Fuel &)) {
    std::sort(refuels.begin(), refuels.end(), c);
}