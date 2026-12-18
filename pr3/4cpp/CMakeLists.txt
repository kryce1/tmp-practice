cmake_minimum_required(VERSION 3.20)
project(task4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Geometry SHARED Geometry.cpp)
target_compile_definitions(Geometry PRIVATE GEOMETRY_EXPORTS)
target_include_directories(Geometry PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
set_target_properties(Geometry PROPERTIES PREFIX "")

add_executable(task4_client main.cpp)
if(UNIX AND NOT APPLE)
    target_link_libraries(task4_client PRIVATE dl)
endif()

set_target_properties(Geometry task4_client PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
if(NOT WIN32)
    set_target_properties(Geometry PROPERTIES
        SUFFIX ".dylib"
        BUILD_RPATH "${CMAKE_BINARY_DIR}/bin"
    )
endif()
