#include "InvalidDateTimeException.h"

// Konstruktor koji postavlja poruku o gresci
InvalidDateTimeException::InvalidDateTimeException(const std::string& msg)
    : message(msg) {}

// Vraca tekst poruke kada se izuzetak baci
const char* InvalidDateTimeException::what() const noexcept {
    return message.c_str();
}
