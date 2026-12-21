//
// Created by Hwang JeongBin on 12/21/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <type_traits>

struct Move {
    std::uint32_t id;
    std::uint16_t x;
    std::uint16_t y;
};

int main() {
    std::cout << std::boolalpha;
    std::cout << std::is_integral_v<int> << ' '
              << std::is_integral_v<bool> << ' '
              << std::is_integral_v<char> << ' '
              << std::is_integral_v<float> << ' '
              << std::is_integral_v<std::byte> << '\n';
    std::cout << std::is_unsigned_v<std::uint8_t> << ' '
              << std::is_signed_v<std::int16_t> << '\n';
    std::cout << std::is_trivially_copyable_v<Move> << ' '
              << std::is_trivially_copyable_v<std::string> << '\n';
}