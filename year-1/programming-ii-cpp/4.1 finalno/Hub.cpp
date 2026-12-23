#include "Hub.h"
#include <iostream>
#include <sstream>

Hub::Hub(const std::string& name, Manufacturer* manufacturer, Channels channels)
    : name(name), manufacturer(manufacturer), channels(channels) {}

bool Hub::addThermometer(const Thermometer& thermometer) {
    if (thermometers.size() >= static_cast<int>(channels)) {
        return false;
    }
    thermometers.push_back(thermometer);
    return true;
}

Thermometer Hub::getThermometer(unsigned int index) const {
    return thermometers.at(index);
}

void Hub::printMeasurements() const {
    for (const auto& t : thermometers) {
        std::cout << t.getMeasurement().toString() << std::endl;
    }
}

std::string Hub::toString() const {
    std::ostringstream oss;
    oss << "Hub: " << name << "\n"
        << "Manufacturer: " << manufacturer->toString() << "\n"
        << "Channels: " << static_cast<int>(channels) << " (max)\n"
        << "Thermometers (" << thermometers.size() << "):\n";
    for (const auto& t : thermometers) {
        oss << " - " << t.toString() << "\n";
    }
    return oss.str();
}

Channels Hub::getChannels() const {
    return channels;
}