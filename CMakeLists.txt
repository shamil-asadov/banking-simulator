cmake_minimum_required(VERSION 3.16)
project(Banking_Simulator)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include headers
include_directories(inc)

# Source files
set(SOURCES
    src/main.cpp
    src/Account.cpp
    src/User.cpp
    src/Transaction.cpp
    src/Admin.cpp
    src/DataManager.cpp
    src/Bank.cpp
)

# Create executable
add_executable(Banking_Simulator ${SOURCES})
