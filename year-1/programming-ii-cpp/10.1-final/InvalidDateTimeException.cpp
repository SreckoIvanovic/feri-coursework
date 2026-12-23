#include "InvalidDateTimeException.h"

// Konstruktor koji postavlja poruku
InvalidDateTimeException::InvalidDateTimeException(const std::string& msg)
    : message(msg) {}

// Vraca tekst poruke
const char* InvalidDateTimeException::what() const noexcept {
    return message.c_str();
}