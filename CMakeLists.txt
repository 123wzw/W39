cmake_minimum_required(VERSION 3.10)
project(RISCV_Simulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
    elf_parser.cpp
    cpu.cpp
    instructions.cpp
)

add_executable(riscv_sim ${SOURCES})

add_executable(test_simulator
    test_simulator.cpp
    cpu.cpp
    instructions.cpp
)
