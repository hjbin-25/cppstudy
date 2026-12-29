//
// Created by Hwang JeongBin on 12/29/26.
//

#include "hex/hex.h"

#include <cstddef>
#include <ostream>
#include <span>

void print_hex(std::ostream& out, std::span<const std::byte> bytes) {
    constexpr char kDigits[] = "0123456789abcdef";
    const char* separator = "";
    for (std::byte b : bytes) {
        const unsigned value = std::to_integer<unsigned>(b);
        out << separator << kDigits[value >> 4] << kDigits[value & 0x0fu];
        separator = " ";
    }
    out << "\n";
}