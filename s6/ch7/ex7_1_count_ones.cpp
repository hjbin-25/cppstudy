//
// Created by Hwang JeongBin on 12/21/26.
//

#include <bit>
#include <concepts>
#include <cstdint>
#include <iostream>

template <std::unsigned_integral T>
int count_ones(T v) {
    int n = 0;

    while (v != 0) {
        n += static_cast<int>(v & 0x1);
        v = static_cast<T>(v >> 1);
    }

    return n;
}

int main() {
    std::uint8_t a = std::uint8_t{0xff};
    std::uint32_t b = std::uint32_t{0x0f0f};
    std::uint64_t c = std::uint64_t{1} << 63;

    std::cout << count_ones(a) << ' ' << count_ones(b) << ' ' << count_ones(c) << '\n';
    std::cout << std::popcount(a) << ' ' << std::popcount(b) << ' ' << std::popcount(c) << '\n';

    // count_ones(-1);
    // std::popcount(-1);
}