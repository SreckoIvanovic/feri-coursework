cmake_minimum_required(VERSION 3.29)
project(5_2)

set(CMAKE_CXX_STANDARD 20)

add_executable(5_2 naloga0502.cpp
        Person.h
        Person.cpp
        Account.h
        Account.cpp
        SavingAccount.h
        SavingAccount.cpp
        Bank.h
        Bank.cpp
        DateTime.cpp
        ForeignAccount.h
        ForeignAccount.cpp)
