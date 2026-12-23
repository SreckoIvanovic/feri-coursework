#ifndef TASK0401_MANUFACTURER_H
#define TASK0401_MANUFACTURER_H

#include <string>

class Manufacturer {
private:
    std::string name;
    std::string county;
public:
    Manufacturer(const std::string &name, const std::string &county);
    const std::string &getName() const;
    void setName(const std::string &name);
    const std::string &getCounty() const;
    void setCounty(const std::string &county);
    std::string toString() const;
};

#endif