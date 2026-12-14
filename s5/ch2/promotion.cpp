//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstdint>
#include <iostream>
#include <type_traits>

int main() {
    std::uint8_t a = 200;
    std::uint8_t b = 100;

    std::cout << "a + b = " << a + b << "\n";
    std::cout << "a + b is int: " << std::is_same_v<decltype(a + b), int> << "\n";

    std::uint8_t sum = a + b;
    std::cout << "sum = " << static_cast<unsigned>(sum) << "\n";

    std::uint8_t m = 0x0f;
    std::cout << "~m = " << ~m << "\n";
    std::cout << "uint8_t(~m) = " << static_cast<unsigned>(static_cast<uint8_t>(~m)) << "\n";

    std::uint8_t letter = 65;
    std::cout << "cout letter: " << letter << "\n";
    std::cout << "cast: " << static_cast<unsigned>(letter) << "\n";
}