#include "DateTime.h"
#include <sstream>
#include <iomanip>

DateTime::DateTime(int hour, int minute, int second)
    : hour(hour), minute(minute), second(second) {}

int DateTime::getHour() const {
    return hour;
}

int DateTime::getMinute() const {
    return minute;
}

int DateTime::getSecond() const {
    return second;
}

std::string DateTime::toString() const {
    std::ostringstream ss;
    ss << std::setfill('0') << std::setw(2) << hour << ":"
       << std::setw(2) << minute << ":"
       << std::setw(2) << second;
    return ss.str();
}
