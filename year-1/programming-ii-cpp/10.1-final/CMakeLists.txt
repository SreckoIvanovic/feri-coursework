cmake_minimum_required(VERSION 3.29)
project(New_folder)

set(CMAKE_CXX_STANDARD 20)

add_executable(New_folder naloga1001.cpp
        DateTime.cpp
        InvalidFileException.cpp
        Match.cpp
        Stadium.cpp
        Ticket.cpp
        TicketShop.cpp
        VipTicket.cpp
        InvalidDateTimeException.cpp)
