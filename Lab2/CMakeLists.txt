cmake_minimum_required(VERSION 3.16)

add_executable(Lab2 "Lab2.cpp" "Lab2.h")
target_include_directories(Lab2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(Lab2 PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES)

# Тесты
include(FetchContent)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(ArrayTests "tests/ArrayTests.cpp")
target_include_directories(ArrayTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(ArrayTests PRIVATE GTest::gtest_main)
set_target_properties(ArrayTests PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES)

include(GoogleTest)
gtest_discover_tests(ArrayTests)
