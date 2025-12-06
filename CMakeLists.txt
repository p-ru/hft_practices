# 1. Required Boilerplate
cmake_minimum_required(VERSION 3.20)
project(HFT_Practices)

# 2. Set the Standard (C++20)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(
    -O3                 # Max optimization
    -march=native       # Use AVX2/AVX512 instructions for your specific CPU
    -fno-exceptions     # Disable try/catch overhead (Critical for HFT)
    -fno-rtti           # Disable runtime type info overhead
    -Wall               # Show warnings
    -Wextra             # Show more warnings
)

add_subdirectory(src/generator)
add_subdirectory(src/orderbook)

