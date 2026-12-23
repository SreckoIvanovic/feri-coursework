cmake_minimum_required(VERSION 3.29)
project(4_2)

set(CMAKE_CXX_STANDARD 20)

add_executable(4_2 naloga0402.cpp
        Manufacturer.h
        Manufacturer.cpp
        LocationType.h
        Location.h
        Location.cpp
        Range.h
        Range.cpp
        TemperatureUnit.h
        Thermometer.h
        Thermometer.cpp
        DateTime.cpp
        DateTime.h
        Measurement.h
        Measurement.cpp
        Hub.h
        Hub.cpp)
