#ifndef INVALIDDATETIMEEXCEPTION_H
#define INVALIDDATETIMEEXCEPTION_H

#include <exception>
#include <string>

// Klasa za izuzetak koji se baca ako datum nije validan
class InvalidDateTimeException : public std::exception {
private:
    std::string message; // Tekst poruke o gresci

public:
    // Konstruktor koji prima tekst poruke
    explicit InvalidDateTimeException(const std::string& msg);

    // Vraca poruku kada se izuzetak aktivira
    const char* what() const noexcept override;
};

#endif
