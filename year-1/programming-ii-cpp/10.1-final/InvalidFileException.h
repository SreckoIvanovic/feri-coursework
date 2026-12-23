#ifndef INVALIDFILEEXCEPTION_H
#define INVALIDFILEEXCEPTION_H

#include <exception>
#include <string>

// Klasa koja predstavlja izuzetak ako fajl nije ispravan ili ne postoji
// Nasleđuje std::exception kako bi mogla da se koristi sa try-catch mehanizmom
class InvalidFileException : public std::exception {
private:
    // Poruka koja opisuje problem
    std::string message;

public:
    // Konstruktor koji prima poruku i cuva je
    explicit InvalidFileException(const std::string& msg);

    // Metoda koja vraca poruku kada se izuzetak pozove
    const char* what() const noexcept override;
};

#endif
