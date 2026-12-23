cmake_minimum_required(VERSION 3.29)
project(10_1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(10_1 naloga1001.cpp
        DateTime.h
        DateTime.cpp
        Stadium.h
        Stadium.cpp
        Ticket.h
        InvalidFileException.cpp
        TicketShop.cpp
        Match.cpp
        VipTicket.cpp
        Ticket.cpp
        InvalidDateTimeException.h
        InvalidDateTimeException.cpp
        main.cpp
        main.cpp
        main.cpp
        main.cpp)
