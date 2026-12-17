cmake_minimum_required(VERSION 3.16)
project(ensmasteel_jetson CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# yaml-cpp : lecture de config.yaml
find_package(yaml-cpp QUIET)
if(NOT yaml-cpp_FOUND)
    FetchContent_Declare(yaml-cpp
        GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
        GIT_TAG 0.8.0)
    set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(yaml-cpp)
endif()

find_package(Threads REQUIRED)

add_library(ensmasteel_core
    src/utils.cpp
    src/config.cpp
    src/geometry.cpp
    src/watchdog.cpp
    src/protocol.cpp
    src/serial_port.cpp
    src/robot_link.cpp
    src/vision_link.cpp
    src/lidar.cpp
    src/world.cpp
    src/nav.cpp
    src/safety.cpp
    src/tasks.cpp
    src/strategy.cpp
    src/recorder.cpp
    sim/sim_link.cpp
    sim/sim_vision.cpp
)
target_include_directories(ensmasteel_core PUBLIC src sim)
target_link_libraries(ensmasteel_core PUBLIC yaml-cpp::yaml-cpp Threads::Threads)
target_compile_options(ensmasteel_core PRIVATE -Wall -Wextra)

add_executable(ensmasteel app/main.cpp)
target_link_libraries(ensmasteel PRIVATE ensmasteel_core)

# Tests
option(ENSMASTEEL_BUILD_TESTS "Build tests" ON)
if(ENSMASTEEL_BUILD_TESTS)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
    enable_testing()
    add_executable(ensmasteel_tests
        tests/test_geometry.cpp
        tests/test_protocol.cpp
        tests/test_config.cpp
        tests/test_safety.cpp
        tests/test_utils.cpp
    )
    target_link_libraries(ensmasteel_tests PRIVATE ensmasteel_core GTest::gtest_main)
    target_compile_definitions(ensmasteel_tests PRIVATE
        ENSMASTEEL_CONFIG_PATH="${CMAKE_CURRENT_SOURCE_DIR}/config/config.yaml")
    include(GoogleTest)
    gtest_discover_tests(ensmasteel_tests)
endif()
