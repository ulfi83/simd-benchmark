cmake_minimum_required(VERSION 4.3)
project(branchless_toupper)

set(CMAKE_CXX_STANDARD 26)

find_package(benchmark CONFIG REQUIRED)


add_executable(branchless_toupper
        main.cpp
        toupper.cpp
)

add_executable(branchless_toupper_bench
        upper_bench.cpp
        toupper.cpp
)
target_compile_options(branchless_toupper_bench PRIVATE
        -g
        #-march=native
        #-fopt-info-vec-optimized
        #-fopt-info-vec-missed
)
target_link_libraries(branchless_toupper_bench PRIVATE
        benchmark::benchmark
        benchmark::benchmark_main
)
