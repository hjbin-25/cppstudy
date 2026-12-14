//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <bit>
#include <cstdint>
#include <cstring>
#include <iostream>

int main() {
    float f = 1.0f;

    std::uint32_t a = 0;
    std::memcpy(&a, &f, sizeof a);
    std::cout << "memcpy:   " << hex32(a) << "\n";

    std::uint32_t b = std::bit_cast<std::uint32_t>(f);
    std::cout << "bit_cast: " << hex32(b) << "\n";

    float back = std::bit_cast<float>(b);
    std::cout << "back: " << back << "\n";
}