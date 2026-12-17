//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>

int main() {
    std::byte hi{0x12};
    std::byte lo{0x34};

    auto v = (std::to_integer<std::uint16_t>(hi) << 8) | std::to_integer<std::uint8_t>(lo);
    static_assert(std::is_same_v<decltype(v), int>);

    std::uint16_t fixed = static_cast<std::uint16_t>(
        (std::to_integer<std::uint16_t>(hi) << 8) | std::to_integer<std::uint8_t>(lo));

    auto w = std::to_integer<std::uint32_t>(hi) << 24;
    static_assert(std::is_same_v<decltype(w), std::uint32_t>);

    std::cout << sizeof(v) << ' ' << sizeof(fixed) << ' ' << sizeof(w) << ' '
              << std::hex << fixed << '\n';
}