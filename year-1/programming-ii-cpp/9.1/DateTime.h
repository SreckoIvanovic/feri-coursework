#ifndef DATETIME_H
#define DATETIME_H

#include <string>

class DateTime {
private:
    int hour;
    int minute;
    int second;

public:
    DateTime(int hour = 0, int minute = 0, int second = 0);

    int getHour() const;
    int getMinute() const;
    int getSecond() const;

    std::string toString() const;
};

#endif
