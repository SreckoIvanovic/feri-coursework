#include "TextUtility.h"
#include <iostream>
#include <string>

int main() {
    std::string s1 = "Hello123";
    std::string s2 = "Hello_World";
    std::string s3 = "Hello World";
    std::string s4 = "HELLO";
    std::string s5 = "Srecko?";

    // Testiranje isAlphanumeric metode
    std::cout << "Is '" << s1 << "' alphanumeric? "
              << (TextUtility::isAlphanumeric(s1) ? "Yes" : "No") << std::endl;
    std::cout << "Is '" << s2 << "' alphanumeric? "
              << (TextUtility::isAlphanumeric(s2) ? "Yes" : "No") << std::endl;

    // Testiranje difference metode
    std::cout << "Difference between 'Srecko' and 'Srecke': "
              << TextUtility::difference("Srecko", "Srecke") << std::endl;
    std::cout << "Difference between 'Srecko' and 'Sreckooooo': "
              << TextUtility::difference("Srecko", "Sreckooooo") << std::endl;

    // Testiranje replace metode
    std::cout << "Replacing 'World' with 'C++' in 'Hello World': "
              << TextUtility::replace(s3, "World", "C++") << std::endl;

    // Testiranje toUpperCase metode
    std::cout << "Uppercase version of 'srecko': "
              << TextUtility::toUpperCase("srecko") << std::endl;

    // Testiranje countVowels metode
    std::cout << "Count of vowels in '" << s5 << "': "
              << TextUtility::countVowels(s5) << std::endl;

    return 0;
}
