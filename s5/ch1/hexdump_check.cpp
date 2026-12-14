//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <cstdint>
#include <iostream>

int main() {
    unsigned char raw[4] = { 0xde, 0xad, 0xbe, 0xef };
    std::cout << to_hex(raw, sizeof(raw)) << "\n";

    const char text[] = "AB";            // 'A', 'B', '\0' 세 바이트
    std::cout << to_hex(text, sizeof text) << "\n";

    std::uint32_t v = 0x2a;
    std::cout << hex32(v) << " " << hex16(0xbeef) << " " << hex8(7) << "\n";
}