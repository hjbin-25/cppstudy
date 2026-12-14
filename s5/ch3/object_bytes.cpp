//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    std::uint32_t x = 0x01020304;

    const unsigned char* p = reinterpret_cast<const unsigned char*>(&x);
    std::cout << "sizeof x = " << sizeof x << "\n";
    std::cout << "p[0] = " << static_cast<unsigned>(p[0]) << "\n";
    std::cout << "bytes: " << to_hex(&x, sizeof x) << "\n";

    const std::byte* bp = reinterpret_cast<const std::byte*>(&x);
    std::cout << "bp[3] = " << std::to_integer<unsigned>(bp[3]) << "\n";
}