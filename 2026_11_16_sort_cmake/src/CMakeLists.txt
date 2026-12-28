cmake_minimum_required(VERSION 3.14)
project(sort_cmake_project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Полезный ключик для тех, кто использует Visual Studio.
set(CMAKE_SUPPRESS_REGENERATION true)

enable_testing()

# Чтобы dll и exe лежали в одной папке (важно для Windows)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

get_filename_component(GTEST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../lib/googletest" ABSOLUTE)

set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
add_subdirectory("${GTEST_DIR}" "${CMAKE_BINARY_DIR}/googletest")

add_subdirectory(sort)
set(SORT_LIB sort_lib)

add_subdirectory(test)
add_subdirectory(benchmark)