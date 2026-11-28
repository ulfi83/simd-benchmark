#include "toupper.hpp"

#include <array>
#include <ranges>
#include <simd>

void str_toupper1(char* const str, const std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        if (char& ch = str[i]; ch >= 'a' && ch <= 'z') {
            ch -= 'a' - 'A';
        }
    }
}

void str_toupper2(char* const str, const std::size_t count) {
    constexpr auto delta = static_cast<unsigned char>('a' - 'A');
    for (std::size_t i = 0; i < count; ++i) {
        char& ch = str[i];
        const auto n = (ch >= 'a' && ch <= 'z');
        ch -= delta * n;
    }
}


void str_toupper3(char* const str, const std::size_t count) {
    static constexpr auto chars = [] constexpr {
        std::array<char, 256> r{};
        std::ranges::fill(r, 0);
        for (const auto i : std::views::iota('a', static_cast<char>('z' + 1))) {
            r[i] = 32;
        }
        return r;
    }();

    for (std::size_t i = 0; i < count; ++i) {
        const char ch = str[i];
        str[i] -= chars[static_cast<unsigned char>(ch)];
    }
}

void str_toupper4(char* const str, const std::size_t count) {
    using V = std::simd::vec<char>;
    constexpr auto kLanes = V::size();

    constexpr V lower_a{'a'};
    constexpr V lower_z{'z'};
    constexpr V case_delta{'a' - 'A'};

    std::size_t i = 0;
    for (; i + kLanes <= count; i += kLanes) {
        auto v = std::simd::unchecked_load(&str[i], kLanes);

        const auto is_lowercase = v >= lower_a && v <= lower_z;
        v -= is_lowercase * case_delta;

        std::simd::unchecked_store(v, str + i, kLanes);
    }
    for (; i < count; ++i) {
        char& ch = str[i];
        const auto n = (ch >= 'a' && ch <= 'z');
        ch -= ('a' - 'A') * n;
    }
}

void str_toupper5(char* const str, const std::size_t count) {
    using V = std::simd::vec<char>;
    constexpr auto kLanes = V::size();

    constexpr V lower_a{'a'};
    constexpr V lower_z{'z'};
    constexpr V case_delta{'a' - 'A'};

    std::size_t i = 0;
    for (; i + kLanes <= count; i += kLanes) {
        auto v = std::simd::unchecked_load(&str[i], kLanes);

        const auto is_lowercase = v >= lower_a && v <= lower_z;
        v = std::simd::select(is_lowercase, v - case_delta, v);

        std::simd::unchecked_store(v, str + i, kLanes);
    }
    for (; i < count; ++i) {
        char& ch = str[i];
        const auto n = (ch >= 'a' && ch <= 'z');
        ch -= ('a' - 'A') * n;
    }
}

std::size_t num_uppercase1(const char *str, const std::size_t count) {
    std::size_t n = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const auto ch = str[i];
        n += static_cast<unsigned char>(ch - 'A') <= ('Z' - 'A');
    }
    return n;
}

std::size_t num_uppercase2(const char *str, const std::size_t count) {
    using V = std::simd::vec<char>;
    constexpr auto kLanes = V::size();

    constexpr auto upper_a = V{'A'};
    constexpr auto upper_z = V{'Z'};

    std::size_t i = 0;
    std::size_t sum = 0;
    for (; i + kLanes <= count; i += kLanes) {
        auto v = std::simd::unchecked_load(&str[i], kLanes);

        const auto is_uppercase = v >= upper_a && v <= upper_z;
        sum += std::simd::reduce_count(is_uppercase);
    }

    return sum + num_uppercase1(str + i, count - i);
}
