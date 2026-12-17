cmake_minimum_required(VERSION 3.14)

project(hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(add_lib src/add.cpp src/add.h)
target_include_directories(add_lib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

add_executable(hello src/main.cpp)
target_link_libraries(hello PRIVATE add_lib)

include(FetchContent)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)
set(CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE PRE_TEST)

add_executable(test_basic tests/test_basic.cpp)
target_link_libraries(test_basic PRIVATE add_lib GTest::gtest_main)
gtest_discover_tests(test_basic)