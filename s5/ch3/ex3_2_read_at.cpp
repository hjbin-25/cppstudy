//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>

// p에 대해 부르는 쪽이 보장할 것
std::uint32_t load_u32_native(const std::byte* p) {
    std::uint32_t result;
    std::memcpy(&result, p, 4);
    return result;
}

int main() {
    std::byte buf[8] = {};
    for (std::size_t i = 1; i <= 4; ++i)
        buf[i] = std::byte{0x2a};

    std::cout << "to_hex: " << to_hex(buf) << "\n";
    std::uint32_t v = load_u32_native(buf + 1);
    std::cout << "load_u32_native: " << hex32(v) << "\n";
}