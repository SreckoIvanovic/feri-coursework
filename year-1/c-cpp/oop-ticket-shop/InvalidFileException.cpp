#include "InvalidFileException.h"

// Konstruktor koji prima poruku i postavlja je u privatnu promenljivu
InvalidFileException::InvalidFileException(const std::string& msg)
    : message(msg) {}

// Metoda koja vraca tekst poruke kada se izuzetak aktivira
const char* InvalidFileException::what() const noexcept {
    return message.c_str();
}