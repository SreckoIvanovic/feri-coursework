#ifndef TEXTUTILITY_H
#define TEXTUTILITY_H

#include <string>

class TextUtility {
private:
    TextUtility() {} // Privatni konstruktor onemogucava instanciranje

public:
    static bool isAlphanumeric(const std::string &str);
    static std::string difference(const std::string &str1, const std::string &str2);
    static std::string replace(const std::string &str, const std::string &searchStr, const std::string &replaceStr);
    static std::string toUpperCase(const std::string &str);
    static int countVowels(const std::string &str);
};

#endif // TEXTUTILITY_H