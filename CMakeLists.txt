
cmake_minimum_required(VERSION 3.20)
project(AirDefenseSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(sim src/main.cpp)
target_include_directories(sim PRIVATE include)