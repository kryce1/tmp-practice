cmake_minimum_required(VERSION 3.20)
project(task2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(MathLib SHARED MathLib.cpp)
target_compile_definitions(MathLib PRIVATE MATHLIB_EXPORTS)
target_include_directories(MathLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(task2_client main.cpp)
target_link_libraries(task2_client PRIVATE MathLib)

set_target_properties(MathLib task2_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
if(NOT WIN32)
    set_target_properties(MathLib PROPERTIES BUILD_RPATH "${CMAKE_BINARY_DIR}/bin")
endif()
