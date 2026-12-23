cmake_minimum_required(VERSION 3.29)
project(4_1_finalno)

set(CMAKE_CXX_STANDARD 20)

add_executable(4_1_finalno naloga0401.cpp
        Hub.cpp
        Hub.h
        Thermometer.cpp
        Thermometer.h
        Measurement.cpp
        Measurement.h
        DateTime.cpp
        DateTime.h
        Manufacturer.cpp
        Manufacturer.h
        TemperatureUnit.h)
