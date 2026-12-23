#ifndef PRIPRAVEPROGA_UNPARSABLEDATEEXCEPTION_H
#define PRIPRAVEPROGA_UNPARSABLEDATEEXCEPTION_H
#include <iostream>
#include <exception>

class UnparseableDateException : public std::exception{
private:
    std::string message;
public:
    UnparseableDateException(std::string date){
        message = "Unparseable date: " + date;
    };

    const char* what() const noexcept override{
        message.c_str();
    };
};

#endif //PRIPRAVEPROGA_UNPARSABLEDATEEXCEPTION_H
