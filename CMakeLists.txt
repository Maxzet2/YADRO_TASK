cmake_minimum_required(VERSION 3.12)

project(
    TapeSorter
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.12.1
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_library(
    tape_lib

    src/FileTape.cpp
    src/TapeConfig.cpp
    src/ExternalSorter.cpp
)

target_include_directories(
    tape_lib
    PUBLIC
    ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(
    tape_lib
    Threads::Threads
)

add_executable(
    tape_sorter

    src/main.cpp
)

target_link_libraries(
    tape_sorter
    tape_lib
)

add_executable(
    tape_tests

    tests/TapeConfigTests.cpp
    tests/FileTapeTests.cpp
    tests/ExternalSorterTests.cpp
)

target_include_directories(
    tape_tests
    PUBLIC
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/tests
)

target_link_libraries(
    tape_tests

    tape_lib
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(tape_tests)