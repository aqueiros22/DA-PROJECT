cmake_minimum_required(VERSION 3.27)
project(Projeto_DA)

set(CMAKE_CXX_STANDARD 14)

include_directories(../headers)

add_executable(Projeto_DA
        ../headers/City.h
        ../headers/Data.h
        ../headers/Graph.h
        ../headers/Menu.h
        ../headers/Pipe.h
        ../headers/Reservoir.h
        ../headers/Stations.h
        ../src/City.cpp
        ../src/Data.cpp
        ../src/main.cpp
        ../src/Menu.cpp
        ../src/Pipe.cpp
        ../src/Reservoir.cpp
        ../src/Stations.cpp
        ../headers/MutablePriorityQueue.h)
