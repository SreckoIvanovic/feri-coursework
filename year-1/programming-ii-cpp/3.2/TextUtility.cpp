#include "TextUtility.h"
#include <cctype>
#include <algorithm>

// Proverava da li string sadrži samo slova i brojeve
bool TextUtility::isAlphanumeric(const std::string &str) {
    for (size_t i = 0; i < str.length(); i++) {  // Iteracija preko indeksa
        if (!std::isalnum(str[i])) {  // Provera da li je karakter alfanumerički
            return false;
        }
    }
    return true;
}

// Vraća string koji pokazuje razliku između dva stringa
std::string TextUtility::difference(const std::string &str1, const std::string &str2) {
    std::string result;
    size_t maxLength = std::max(str1.length(), str2.length());
    for (size_t i = 0; i < maxLength; ++i) {
        if (i < str1.length() && i < str2.length() && str1[i] == str2[i]) {
            result += str1[i];
        } else {
            result += '-';
        }
    }
    return result;
}

// Zamena svih pojava searchStr sa replaceStr unutar str
std::string TextUtility::replace(const std::string &str, const std::string &searchStr, const std::string &replaceStr) {
    std::string result = str;
    size_t pos = 0;
    while ((pos = result.find(searchStr, pos)) != std::string::npos) {
        result.replace(pos, searchStr.length(), replaceStr);
        pos += replaceStr.length();
    }
    return result;
}

// Pretvara string u velika slova
std::string TextUtility::toUpperCase(const std::string &str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

// Prebrojava samoglasnike u stringu
int TextUtility::countVowels(const std::string &str) {
    int count = 0;
    for (char c : str) {
        char lower = std::tolower(c);
        if (lower == 'a' || lower == 'e' || lower == 'i' || lower == 'o' || lower == 'u') {
            ++count;
        }
    }
    return count;
}
