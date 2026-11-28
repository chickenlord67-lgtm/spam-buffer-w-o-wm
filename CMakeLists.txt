cmake_minimum_required(VERSION 3.21)
project(hide-spam-label VERSION 1.0.0)

add_library(${PROJECT_NAME} SHARED src/main.cpp)

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK.")
else()
    message(STATUS "Found Geode SDK at $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})
