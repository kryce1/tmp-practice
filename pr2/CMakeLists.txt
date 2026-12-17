cmake_minimum_required(VERSION 3.20)
project(sigscan LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(miniz STATIC
    third_party/miniz/miniz.c
    third_party/miniz/miniz_tdef.c
    third_party/miniz/miniz_tinfl.c
    third_party/miniz/miniz_zip.c
)
target_include_directories(miniz PUBLIC third_party/miniz)

add_executable(sigscan
    src/main.cpp
    src/search.cpp
    src/scanner.cpp
)
target_include_directories(sigscan PRIVATE src)
target_link_libraries(sigscan PRIVATE miniz)

add_executable(test_search
    tests/test_search.cpp
    src/search.cpp
)
target_include_directories(test_search PRIVATE src)

enable_testing()
add_test(
    NAME block_boundary_search
    COMMAND test_search
)

if (MSVC)
    target_compile_options(sigscan PRIVATE /W4 /EHsc)
else()
    target_compile_options(sigscan PRIVATE -Wall -Wextra -Wpedantic)
endif()
