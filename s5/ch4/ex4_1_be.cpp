//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>

void write_u16_be(std::byte* p, std::uint16_t v) {
    p[0] = static_cast<std::byte>((v >> 8) & 0xff);
    p[1] = static_cast<std::byte>(v & 0xff);

}

void write_u32_be(std::byte* p, std::uint32_t v) {
    p[0] = static_cast<std::byte>((v >> 24) & 0xff);
    p[1] = static_cast<std::byte>((v >> 16) & 0xff);
    p[2] = static_cast<std::byte>((v >> 8) & 0xff);
    p[3] = static_cast<std::byte>(v & 0xff);
}

std::uint16_t read_u16_be(const std::byte* p) {
    return static_cast<std::uint16_t>((std::to_integer<std::uint16_t>(p[0]) << 8)
        | std::to_integer<std::uint16_t>(p[1]));
}

std::uint32_t read_u32_be(const std::byte* p) {
    return static_cast<std::uint32_t>((std::to_integer<std::uint32_t>(p[0]) << 24)
        | (std::to_integer<std::uint32_t>(p[1]) << 16)
        | (std::to_integer<std::uint32_t>(p[2]) << 8)
        | std::to_integer<std::uint32_t>(p[3]));
}

// std::byte buf[6]에 u16 0x1234, 이어서 u32 0xdeadbeef를 쓰고 to_hex로 찍는다.
// 다시 읽어 hex16/hex32로 찍는다. 최상위 비트가 1인 0x80000001도 써서 읽어 본다
int main() {
    std::byte buf[6] = {};
    write_u16_be(buf, 0x1234);
    write_u32_be(buf + 2, 0xdeadbeef);

    std::cout << to_hex(buf, sizeof buf) << "\n";
    std::cout << hex16(read_u16_be(buf)) << "\n";
    std::cout << hex32(read_u32_be(buf + 2)) << "\n";

    write_u32_be(buf + 2, 0x80000001);
    std::cout << hex16(read_u16_be(buf)) << "\n";
    std::cout << hex32(read_u32_be(buf + 2)) << "\n";
}