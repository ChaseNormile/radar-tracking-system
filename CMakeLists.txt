cmake_minimum_required(VERSION 3.20)

project(
    RadarTrackingSystem
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(
    radar_core
    src/target.cpp
)

target_include_directories(
    radar_core
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

add_executable(
    radar_simulator
    src/main.cpp
)

target_link_libraries(
    radar_simulator
    PRIVATE
    radar_core
)

if(MSVC)
    target_compile_options(
        radar_core
        PRIVATE
        /W4
    )
else()
    target_compile_options(
        radar_core
        PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()