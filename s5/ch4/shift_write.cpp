//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    std::uint32_t value = 0x0a0b0c0d;
    std::byte out[4];

    out[0] = static_cast<std::byte>((value >> 24) & 0xff);
    out[1] = static_cast<std::byte>((value >> 16) & 0xff);
    out[2] = static_cast<std::byte>((value >> 8) & 0xff);
    out[3] = static_cast<std::byte>(value & 0xff);
    std::cout << "wire: " << to_hex(out, sizeof out) << "\n";

    std::uint32_t back = (std::to_integer<std::uint32_t>(out[0]) << 24)
                    | (std::to_integer<std::uint32_t>(out[1]) << 16)
                    | (std::to_integer<std::uint32_t>(out[2]) << 8)
                    | std::to_integer<std::uint32_t>(out[3]);
    std::cout << "back: " << hex32(back) << "\n";
}