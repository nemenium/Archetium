cmake_minimum_required(VERSION 4.2)
project(Archetium)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Archetium SHARED
        include/core/Archetium.h
        src/core/Entity.cpp
        include/core/Entity.h
        src/core/System.cpp
        include/core/System.h
        src/core/Archetype.cpp
        include/core/Archetype.h
        src/core/Chunk.cpp
        include/core/Chunk.h
        src/core/World.cpp
        include/core/World.h
        include/core/Hash.h
)

target_include_directories(Archetium PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

enable_testing()

add_subdirectory(sandbox)