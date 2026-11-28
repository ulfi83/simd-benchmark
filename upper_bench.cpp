#include <benchmark/benchmark.h>

#include <cstddef>
#include <cstdint>
#include <random>
#include <string>
#include <string_view>

#include "toupper.hpp"

namespace {

using ToupperFn = void (*)(char*, std::size_t);
using CountUppercaseFn = std::size_t (*)(const char*, std::size_t);
using InputGenerator = std::string (*)(std::size_t);

constexpr int64_t kMinSize = 64;
constexpr int64_t kMaxSize = 1 << 20;

std::string make_lowercase_string(const std::size_t size) {
    std::string input(size, '\0');

    for (std::size_t i = 0; i < size; ++i) {
        input[i] = static_cast<char>('a' + (i % 26));
    }

    return input;
}

std::string make_uppercase_string(const std::size_t size) {
    std::string input(size, '\0');

    for (std::size_t i = 0; i < size; ++i) {
        input[i] = static_cast<char>('A' + (i % 26));
    }

    return input;
}

std::string make_mixed_string(const std::size_t size) {
    constexpr std::string_view pattern =
        "Hello, World! abcdefghijklmnopqrstuvwxyz ABCDEFGHIJKLMNOPQRSTUVWXYZ 0123456789 ";

    std::string input;
    input.reserve(size);

    while (input.size() < size) {
        input.append(pattern);
    }

    input.resize(size);
    return input;
}

std::string make_non_alpha_string(const std::size_t size) {
    constexpr std::string_view pattern =
        "0123456789 !@#$%^&*()_+-=[]{};':\",./<>?\\| ";

    std::string input;
    input.reserve(size);

    while (input.size() < size) {
        input.append(pattern);
    }

    input.resize(size);
    return input;
}

std::string make_random_ascii_string(const std::size_t size) {
    std::string input(size, '\0');

    std::mt19937 rng{0xC0FFEE};
    std::uniform_int_distribution<int> dist{32, 126};

    for (char& ch : input) {
        ch = static_cast<char>(dist(rng));
    }

    return input;
}

void bench_str_toupper(
    benchmark::State& state,
    const ToupperFn fn,
    const InputGenerator make_input
) {
    const auto size = static_cast<std::size_t>(state.range(0));

    const std::string original = make_input(size);
    std::string buffer;

    for (auto _ : state) {
        state.PauseTiming();
        buffer = original;
        state.ResumeTiming();

        fn(buffer.data(), buffer.size());

        benchmark::DoNotOptimize(buffer.data());
        benchmark::ClobberMemory();
    }

    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(size));
}

void bench_num_uppercase(
    benchmark::State& state,
    const CountUppercaseFn fn,
    const InputGenerator make_input
) {
    const auto size = static_cast<std::size_t>(state.range(0));

    const std::string input = make_input(size);

    for (auto _ : state) {
        benchmark::DoNotOptimize(input.data());

        const auto result = fn(input.data(), input.size());

        benchmark::DoNotOptimize(result);
        benchmark::DoNotOptimize(input.data());
        benchmark::ClobberMemory();
    }

    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(size));
}

void register_toupper_benchmark(
    const char* const name,
    const ToupperFn fn,
    const InputGenerator make_input
) {
    benchmark::RegisterBenchmark(name, bench_str_toupper, fn, make_input)
        ->RangeMultiplier(4)
        ->Range(kMinSize, kMaxSize);
}

void register_count_benchmark(
    const char* const name,
    const CountUppercaseFn fn,
    const InputGenerator make_input
) {
    benchmark::RegisterBenchmark(name, bench_num_uppercase, fn, make_input)
        ->RangeMultiplier(4)
        ->Range(kMinSize, kMaxSize);
}

void register_distribution(
    const char* const distribution_name,
    const InputGenerator make_input
) {
    {
        const std::string name = std::string{"str_toupper1/"} + distribution_name;
        register_toupper_benchmark(name.c_str(), str_toupper1, make_input);
    }
    {
        const std::string name = std::string{"str_toupper2/"} + distribution_name;
        register_toupper_benchmark(name.c_str(), str_toupper2, make_input);
    }
    {
        const std::string name = std::string{"str_toupper3/"} + distribution_name;
        register_toupper_benchmark(name.c_str(), str_toupper3, make_input);
    }
    {
        const std::string name = std::string{"str_toupper4/"} + distribution_name;
        register_toupper_benchmark(name.c_str(), str_toupper4, make_input);
    }
    {
        const std::string name = std::string{"str_toupper5/"} + distribution_name;
        register_toupper_benchmark(name.c_str(), str_toupper5, make_input);
    }
    {
        const std::string name = std::string{"num_uppercase1/"} + distribution_name;
        register_count_benchmark(name.c_str(), num_uppercase1, make_input);
    }
    {
        const std::string name = std::string{"num_uppercase2/"} + distribution_name;
        register_count_benchmark(name.c_str(), num_uppercase2, make_input);
    }
}

void register_all_benchmarks() {
    register_distribution("lowercase", make_lowercase_string);
    register_distribution("uppercase", make_uppercase_string);
    register_distribution("mixed", make_mixed_string);
    register_distribution("non_alpha", make_non_alpha_string);
    register_distribution("random_ascii", make_random_ascii_string);
}

const bool registered = [] {
    register_all_benchmarks();
    return true;
}();

} // namespace
