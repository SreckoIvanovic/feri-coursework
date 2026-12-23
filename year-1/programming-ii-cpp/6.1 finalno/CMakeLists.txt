cmake_minimum_required(VERSION 3.29)
project(6_1_finalno)

set(CMAKE_CXX_STANDARD 20)

add_executable(6_1_finalno naloga0601.cpp
        dateTime.cpp
        Hub.cpp
        InfraredThermometer.cpp
        Manufacturer.cpp
        Measurement.cpp
        Sensor.cpp
        Thermometer.cpp
        AirPressureSensor.h
        AirPressureSensor.cpp)
