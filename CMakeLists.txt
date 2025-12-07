cmake_minimum_required(VERSION 3.10)
project(oop_lab05)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

set(gtest_disable_pthreads ON CACHE BOOL "Disable pthreads" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_subdirectory(tests)

add_executable(app src/main.cpp)
target_include_directories(app PRIVATE src)
