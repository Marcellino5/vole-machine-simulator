cmake_minimum_required(VERSION 3.10)
project(VoleMachineSimulator)

#Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Tell the compiler where to find the header files
include_directories(include)

#Find all .cpp files in the src folder automatically
file(GLOB_RECURSE SOURCES "src/*.cpp")

#Create the final executable
add_executable(VoleMachineSimulator main.cpp ${SOURCES})