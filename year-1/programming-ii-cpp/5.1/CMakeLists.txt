cmake_minimum_required(VERSION 3.29)
project(5_1)

set(CMAKE_CXX_STANDARD 20)

add_executable(5_1 naloga0501.cpp
        DateTime.cpp
        Hub.cpp
        Manufacturer.cpp
        Measurement.cpp
        Thermometer.cpp
        InfraredThermometer.h
        InfraredThermometer.cpp
        DigitalThermometer.h
        DigitalThermometer.cpp)
