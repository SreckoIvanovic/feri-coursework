cmake_minimum_required(VERSION 3.29)
project(9_1)

set(CMAKE_CXX_STANDARD 20)

add_executable(9_1 naloga0901.cpp
        DateTime.cpp
        DigitalThermometer.cpp
        Hub.cpp
        InfraredThermometer.cpp
        Manufacturer.cpp
        Measurement.cpp
        Thermometer.cpp
)
