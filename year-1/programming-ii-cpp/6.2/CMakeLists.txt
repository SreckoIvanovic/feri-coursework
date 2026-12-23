cmake_minimum_required(VERSION 3.29)
project(6_2)

set(CMAKE_CXX_STANDARD 20)

add_executable(6_2 naloga0602.cpp
        ColorCode.h
        Graph.h
        Graph.cpp
        Histogram.h
        Histogram.cpp
        PrintUtility.cpp
        VerticalBarGraph.h
        VerticalBarGraph.cpp)
