cmake_minimum_required(VERSION 3.20)
project(skyguard VERSION 0.1.0 LANGUAGES CXX)

option(SKYGUARD_BUILD_TESTS "Build the GoogleTest unit tests" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Put the DLL next to the test program so that Windows finds it.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_subdirectory(flight_software)

if(SKYGUARD_BUILD_TESTS)
  enable_testing()
  add_subdirectory(flight_software/tests)
endif()
