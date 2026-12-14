//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <bit>
#include <cstdint>
#include <iostream>
#include <numbers>

int main() {
    if constexpr (std::endian::native == std::endian::little)
        std::cout << "little endian\n";
    else if constexpr (std::endian::big == std::endian::big)
        std::cout << "big endian\n";
    else
        std::cout << "mixed endian\n";

    std::uint32_t x = 0x0a0b0c0d;
    std::cout << "value: " << hex32(x) << "\n";
    std::cout << "memory: " << to_hex(&x, sizeof x) << "\n";
}
