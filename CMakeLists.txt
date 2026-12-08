cmake_minimum_required(VERSION 3.25)

project(DBZAppelPC LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)

add_executable(DBZAppelPC
    src/main.cpp

    src/graphics/GenesisTileDecoder.cpp
    src/graphics/GenesisPlaneDecoder.cpp
    src/graphics/GenesisResource.cpp
)

target_link_libraries(DBZAppelPC
    PRIVATE SDL3::SDL3
)