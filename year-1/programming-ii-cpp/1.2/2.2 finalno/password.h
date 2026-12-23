#ifndef PASSWORD_H
#define PASSWORD_H

#include <iostream>
#include <string>
#include <vector>

class Password {
private:
    std::string value;
    unsigned int day, month, year;

public:
    Password(std::string val, unsigned int d, unsigned int m, unsigned int y);

    std::string getValue() const;
    unsigned int getDay() const;
    unsigned int getMonth() const;
    unsigned int getYear() const;

    void setValue(const std::string& newVal);
    void setDate(unsigned int d, unsigned int m, unsigned int y);
    std::string toString() const;
};

void menu();
std::string generateRandomString(int minLength, int maxLength);
void fillVector(std::vector<Password>& passwords);
void printVector(const std::vector<Password>& passwords);
void sortVector(std::vector<Password>& passwords);
void printPasswordsContainingA(const std::vector<Password>& passwords);
double calculateAverageLength(const std::vector<Password>& passwords);
void printLongerPasswords(const std::string& inputString, const std::vector<Password>& passwords);
void changePassword(std::vector<Password>& passwords, int index);

#endif
