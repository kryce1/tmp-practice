cmake_minimum_required(VERSION 3.20)
if(APPLE AND NOT DEFINED CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES x86_64 CACHE STRING "" FORCE)
endif()
project(asm_practice LANGUAGES CXX ASM_NASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(VARIANT 1)

if(WIN32)
    set(CMAKE_ASM_NASM_FLAGS
        "${CMAKE_ASM_NASM_FLAGS} -I\"${CMAKE_SOURCE_DIR}/common/\" -DWINDOWS_ABI")
else()
    set(CMAKE_ASM_NASM_FLAGS
        "${CMAKE_ASM_NASM_FLAGS} -I\"${CMAKE_SOURCE_DIR}/common/\"")
    if(APPLE)
        set(CMAKE_ASM_NASM_FLAGS
            "${CMAKE_ASM_NASM_FLAGS} -DMACHO_ABI")
    endif()
endif()

add_executable(t1_disasm 1cpp/main.cpp)

add_executable(t2_first
    2cpp/main.cpp
    2cpp/t2.asm
)

add_executable(t3_branch
    3cpp/main.cpp
    3cpp/t3.asm
)

add_executable(t4_memory
    4cpp/main.cpp
    4cpp/t4.asm
)

add_executable(t5_stack
    5cpp/main.cpp
    5cpp/t5.asm
    5cpp/t5_var.asm
)

foreach(target t1_disasm t2_first t3_branch t4_memory t5_stack)
    target_include_directories(${target} PRIVATE ${CMAKE_SOURCE_DIR}/common)
endforeach()

if(UNIX AND NOT APPLE)
    target_link_options(t1_disasm PRIVATE -no-pie)
    target_link_options(t2_first PRIVATE -no-pie)
    target_link_options(t3_branch PRIVATE -no-pie)
    target_link_options(t4_memory PRIVATE -no-pie)
    target_link_options(t5_stack PRIVATE -no-pie)
endif()
