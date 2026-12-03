cmake_minimum_required(VERSION 4.2)
project(branchless_toupper)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

option(XVEC "Use Intel xvec instead of libstdc++ std::simd" ON)

include(FetchContent)

if (XVEC)
    FetchContent_Declare(
            xvec
            GIT_REPOSITORY https://github.com/intel/xvec.git
            GIT_TAG c4f600a5b99a3dfee7b6fa1954f3c686332bdd91
    )

    FetchContent_MakeAvailable(xvec)
endif()

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
set(BENCHMARK_DOWNLOAD_DEPENDENCIES OFF CACHE BOOL "" FORCE)
set(BENCHMARK_ENABLE_WERROR OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.9.4
)

FetchContent_MakeAvailable(benchmark)

# Google Benchmark builds itself with -pedantic-errors; recent clang (incl. emscripten)
# then rejects its use of __COUNTER__ as a C2y extension.
if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(benchmark PRIVATE -Wno-c2y-extensions)
    target_compile_options(benchmark_main PRIVATE -Wno-c2y-extensions)
endif()

add_executable(branchless_toupper
        main.cpp
        toupper.cpp
)

add_executable(branchless_toupper_bench
        upper_bench.cpp
        toupper.cpp
)

if (EMSCRIPTEN)
    set_target_properties(branchless_toupper PROPERTIES
            SUFFIX ""
    )
    set_target_properties(branchless_toupper_bench PROPERTIES
            SUFFIX ""
    )
endif()

if (XVEC)
    target_compile_definitions(branchless_toupper PRIVATE XVEC)
    target_compile_definitions(branchless_toupper_bench PRIVATE XVEC)

    target_include_directories(branchless_toupper SYSTEM PRIVATE
            ${xvec_SOURCE_DIR}/include
    )
    target_include_directories(branchless_toupper_bench SYSTEM PRIVATE
            ${xvec_SOURCE_DIR}/include
    )
endif()

target_compile_options(branchless_toupper PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
)

target_compile_options(branchless_toupper_bench PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
)

if (EMSCRIPTEN)
    target_compile_options(branchless_toupper PRIVATE
            -msimd128
            -Wno-c2y-extensions
    )
    target_compile_options(branchless_toupper_bench PRIVATE
            -msimd128
            -Wno-c2y-extensions
    )

    target_link_options(branchless_toupper PRIVATE
            -msimd128
    )
    target_link_options(branchless_toupper_bench PRIVATE
            -msimd128
    )
elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_options(branchless_toupper PRIVATE
            -march=native
            -fopt-info-vec-optimized
            -fopt-info-vec-missed
    )
    target_compile_options(branchless_toupper_bench PRIVATE
            -march=native
            -fopt-info-vec-optimized
            -fopt-info-vec-missed
    )
elseif (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(branchless_toupper PRIVATE
            -march=native
            -Wno-c2y-extensions
    )
    target_compile_options(branchless_toupper_bench PRIVATE
            -march=native
            -Wno-c2y-extensions
    )
endif()

target_link_libraries(branchless_toupper_bench PRIVATE
        benchmark::benchmark
        benchmark::benchmark_main
)
