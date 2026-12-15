//
// Created by Hwang JeongBin on 12/15/26.
//

#include <cstdint>
#include <iostream>
#include <optional>

std::optional<std::uint8_t> digit_value(char c) {
    if (c < '0' || c > '9')
        return std::nullopt;
    return static_cast<std::uint8_t>(c - '0');
}

int main() {
    std::optional<std::uint8_t> a = digit_value('7');
    std::optional<std::uint8_t> b = digit_value('x');

    std::cout << "a has value: " << a.has_value() << "\n";
    if (a)
        std::cout << "*a = " << static_cast<unsigned>(*a) << "\n";
    std::cout << "b has value: " << b.has_value() << "\n";
    std::cout << "b.value_or(0) = " << static_cast<unsigned>(b.value_or(0)) << "\n";
    std::cout << "sizeof(optional<uint32_t>) >= 5: " << (sizeof(std::optional<std::uint32_t>) >= 5) << "\n";
}