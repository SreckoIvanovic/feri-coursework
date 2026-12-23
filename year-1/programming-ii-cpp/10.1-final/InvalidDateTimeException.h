#ifndef INVALIDDATETIMEEXCEPTION_H
#define INVALIDDATETIMEEXCEPTION_H

#include <exception>
#include <string>

// Klasa za izuzetak ako je datum nepravilan
class InvalidDateTimeException : public std::exception {
private:
    std::string message; // Poruka o gresci

public:
    // Konstruktor koji prima tekst greske
    explicit InvalidDateTimeException(const std::string& msg);

    // Vraca poruku kad se izuzetak aktivira
    const char* what() const noexcept override;
};

#endif