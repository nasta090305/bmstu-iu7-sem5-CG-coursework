cmake_minimum_required(VERSION 3.27)
project(megalab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

option(BUILD_TESTS "Enable building tests" OFF)

add_subdirectory("${PROJECT_SOURCE_DIR}/src")
if(BUILD_TESTS)
    add_subdirectory("${PROJECT_SOURCE_DIR}/tests")
endif()
