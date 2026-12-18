cmake_minimum_required(VERSION 3.20)
project(task3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ArrayLib SHARED ArrayLib.cpp)
target_compile_definitions(ArrayLib PRIVATE ARRAYLIB_EXPORTS)
target_include_directories(ArrayLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(task3_client main.cpp)
target_link_libraries(task3_client PRIVATE ArrayLib)

set_target_properties(ArrayLib task3_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
if(NOT WIN32)
    set_target_properties(ArrayLib PROPERTIES BUILD_RPATH "${CMAKE_BINARY_DIR}/bin")
endif()
