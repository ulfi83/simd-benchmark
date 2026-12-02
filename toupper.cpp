#include "toupper.hpp"

#include <array>
#include <ranges>

#ifdef XVEC
#include <xvec/simd>
namespace sx = xvec::simd;
#else
#include <simd>
namespace sx = std::simd;
#endif

namespace {
    constexpr auto kCaseDelta = static_cast<unsigned char>('a' - 'A');
    constexpr auto kLowerA = static_cast<unsigned char>('a');
    constexpr auto kLowerZ = static_cast<unsigned char>('z');

    using V = sx::vec<char>;
    constexpr auto kLanes = V::size();

    constexpr V kSimdLowerA{'a'};
    constexpr V kSimdLowerZ{'z'};
    constexpr V kSimdUpperA{'A'};
    constexpr V kSimdUpperZ{'Z'};
    constexpr V kSimdCaseDelta{static_cast<char>(kCaseDelta)};
}

void str_toupper1(char* const str, const std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        if (char& ch = str[i]; ch >= kLowerA && ch <= kLowerZ) {
            ch -= kCaseDelta;
        }
    }
}

void str_toupper2(char* const str, const std::size_t count) {
    for (std::size_t i = 0; i < count; ++i) {
        char& ch = str[i];
        const auto n = (ch >= kLowerA && ch <= kLowerZ);
        ch -= kCaseDelta * n;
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
    std::size_t i = 0;

    for (; i + kLanes <= count; i += kLanes) {
        auto v = sx::unchecked_load(&str[i], kLanes);

        const auto is_lowercase = v >= kSimdLowerA && v <= kSimdLowerZ;
        // Branchless: mask -> 0/1 vector, times delta. Standard C++26 would allow the
        // implicit conversion (`is_lowercase * kSimdCaseDelta`), but xvec only converts a
        // mask to vec<signed char>, not vec<char>, so go via unary + and an explicit cast.
        v -= static_cast<V>(+is_lowercase) * kSimdCaseDelta;

        sx::unchecked_store(v, str + i, kLanes);
    }
    for (; i < count; ++i) {
        char& ch = str[i];
        const auto n = (ch >= 'a' && ch <= 'z');
        ch -= kCaseDelta * n;
    }
}

void str_toupper5(char* const str, const std::size_t count) {
    std::size_t i = 0;

    for (; i + kLanes <= count; i += kLanes) {
        auto v = sx::unchecked_load(&str[i], kLanes);

        const auto is_lowercase = v >= kSimdLowerA && v <= kSimdLowerZ;
        v = sx::select(is_lowercase, v - kSimdCaseDelta, v);

        sx::unchecked_store(v, str + i, kLanes);
    }
    for (; i < count; ++i) {
        char& ch = str[i];
        const auto n = (ch >= 'a' && ch <= 'z');
        ch -= kCaseDelta * n;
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
    std::size_t i = 0;
    std::size_t sum = 0;
    for (; i + kLanes <= count; i += kLanes) {
        auto v = sx::unchecked_load(&str[i], kLanes);

        const auto is_uppercase = v >= kSimdUpperA && v <= kSimdUpperZ;
        sum += sx::reduce_count(is_uppercase);
    }

    return sum + num_uppercase1(str + i, count - i);
}
