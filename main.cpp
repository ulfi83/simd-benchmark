#include <algorithm>
#include <array>
#include <cstring>
#include <iostream>

#include "toupper.hpp"

int main() {
    std::array<char, 256> str{};
    std::ranges::copy("Hello, World! And we should create a longer String for our SIMD program", str.begin());

    const auto len = std::strlen(str.data());

    const auto n1 = num_uppercase1(str.data(), len);
    str_toupper5(str.data(), len);
    const auto n2 = num_uppercase2(str.data(), len);

    std::cout << str.data() << " n1=" << n1 << " n2=" << n2 << std::endl;
    return 0;
}
