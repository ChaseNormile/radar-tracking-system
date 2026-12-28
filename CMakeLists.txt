cmake_minimum_required(VERSION 3.20)

project(
    RadarTrackingSystem
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------
# Core radar library
# --------------------------------------------------

add_library(
    radar_core
    src/target.cpp
    src/radar_sensor.cpp
    src/target_tracker.cpp
    src/tracker_manager.cpp
)

target_include_directories(
    radar_core
    PUBLIC
    ${PROJECT_SOURCE_DIR}/include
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

# --------------------------------------------------
# Main simulation executable
# --------------------------------------------------

add_executable(
    radar_simulator
    src/main.cpp
)

target_link_libraries(
    radar_simulator
    PRIVATE
    radar_core
)


# --------------------------------------------------
# Accuracy benchmark
# --------------------------------------------------

add_executable(
    radar_benchmark
    benchmarks/benchmark.cpp
)

target_link_libraries(
    radar_benchmark
    PRIVATE
    radar_core
)

# --------------------------------------------------
# GoogleTest
# --------------------------------------------------

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

# Prevent GoogleTest from changing the runtime library on Windows.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()


add_executable(
    radar_tests
    tests/test_target.cpp
    tests/test_radar_sensor.cpp
    tests/test_target_tracker.cpp
    tests/test_tracker_manager.cpp
)

target_link_libraries(
    radar_tests
    PRIVATE
    radar_core
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(radar_tests)



