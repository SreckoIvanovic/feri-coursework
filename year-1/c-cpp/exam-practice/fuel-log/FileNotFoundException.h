#ifndef PRIPRAVEPROGA_FILENOTFOUNDEXCEPTION_H
#define PRIPRAVEPROGA_FILENOTFOUNDEXCEPTION_H
#include <iostream>
#include <exception>

class FileNotFoundException : public std::exception{
private:
    std::string message;
public:
    FileNotFoundException(std::string file){
        message = "File " + file + " not found.";
    }

    const char* what() const noexcept override{
        message.c_str();
    }
};

#endif //PRIPRAVEPROGA_FILENOTFOUNDEXCEPTION_H
