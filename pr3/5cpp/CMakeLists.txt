cmake_minimum_required(VERSION 3.20)
project(task5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Statistics SHARED Statistics.cpp)
target_compile_definitions(Statistics PRIVATE STATISTICS_EXPORTS)
target_include_directories(Statistics PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(Statistics PROPERTIES PREFIX "")

add_executable(task5_client main.cpp)
if(UNIX AND NOT APPLE)
    target_link_libraries(task5_client PRIVATE dl)
endif()

set_target_properties(Statistics task5_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
if(NOT WIN32)
    set_target_properties(Statistics PROPERTIES
        SUFFIX ".dylib"
        BUILD_RPATH "${CMAKE_BINARY_DIR}/bin"
    )
endif()
