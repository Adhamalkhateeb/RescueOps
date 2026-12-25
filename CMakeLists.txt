cmake_minimum_required(VERSION 3.20)
project(RescueOps LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(rescueops
    src/main.cpp
    src/Graph.cpp
    src/Scenario.cpp
    src/Dijkstra.cpp
    src/Assignment.cpp
    src/Dispatcher.cpp
)
target_include_directories(rescueops PRIVATE include)
