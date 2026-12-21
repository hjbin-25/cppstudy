//
// Created by Hwang JeongBin on 12/21/26.
//

#include <concepts>
#include <cstdint>
#include <iostream>

template <typename T>
T low_byte_loose(T v) {
    return v & 0xff;
}

template <std::unsigned_integral T>
T low_byte(T v) {
    return static_cast<T>(v) & 0xff;
}

template <typename T>
    requires(std::unsigned_integral<T> && sizeof(T) >= 2)
std::uint8_t high_byte(T v) {
    return static_cast<std::uint8_t>(v >> (sizeof(v) * 8 - 8));
}

int main() {
    std::uint32_t a = 0x1234;
    std::cout << low_byte_loose(a) << ' ' << low_byte(a) << ' '
              << static_cast<int>(high_byte(std::uint16_t{0x1234})) << '\n';
    std::cout << low_byte_loose(-1) << '\n';

    // low_byte(-1);
    // low_byte_loose(2.5);
    // low_byte(2.5);
    // high_byte(std::uint8_t{1});
}