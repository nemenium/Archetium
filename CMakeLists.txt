cmake_minimum_required(VERSION 4.2)
project(Archetium)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Archetium
        include/Archetium.h
        src/Entity.cpp
        include/Entity.h
        src/System.cpp
        include/System.h
        src/Archetype.cpp
        include/Archetype.h
        src/Chunk.cpp
        include/Chunk.h
)
