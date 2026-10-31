cmake_minimum_required(VERSION 3.20)
project(VoleMachineSimulator)

#Use C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Find all .cpp files in the src folder automatically
file(GLOB_RECURSE SOURCES "src/*.cpp")

#Create the final executable
add_executable(VoleMachineSimulator main.cpp ${SOURCES})

#.h files
target_include_directories(VoleMachineSimulator PRIVATE include)