//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <bit>
#include <cstdint>
#include <cstring>
#include <iostream>

std::uint32_t bits_by_memcpy(float f) {
    std::uint32_t ui;
    memcpy(&ui, &f, sizeof ui);
    return ui;
}

std::uint32_t bits_by_bit_cast(float f) {
    return std::bit_cast<std::uint32_t>(f);
}

int main() {
    float values[] = { 1.0f, -2.5f, 0.1f, 0.0f, -0.0f };
    for (float f : values) {
        std::uint32_t a = bits_by_memcpy(f);
        std::uint32_t b = bits_by_bit_cast(f);
        std::cout << f << " -> " << hex32(a) << (a == b ? " same" : " DIFF") << "\n";
    }
}