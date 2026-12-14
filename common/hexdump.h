//
// Created by Hwang JeongBin on 12/14/26.
//

#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>

// data부터 size바이트를 "de ad be ef"처럼 공백으로 구분해 돌려준다.
// const void*: 아무 객체의 주소나 받는다 (int*, float*, 구조체* …). 3장에서 설명.
// data는 이 함수가 끝날 때까지만 읽는다. 저장하지 않는다.
inline std::string to_hex(const void* data, std::size_t size) {
    const char* digits = "0123456789abcdef";
    const unsigned char* p = static_cast<const unsigned char*>(data);
    std::string out;
    out.reserve(size * 3);
    for (std::size_t i = 0; i < size; ++i) {
        if (i != 0)
            out += ' ';
        out += digits[p[i] >> 4];
        out += digits[p[i] & 0x0f];
    }
    return out;
}

inline std::string to_hex(std::span<const std::byte> bytes) {
    return to_hex(bytes.data(), bytes.size());
}

inline std::string hex_digits(std::uint32_t v, int width) {
    const char* digits = "0123456789abcdef";
    std::string out = "0x";
    for (int shift = (width - 1) * 4; shift >= 0; shift-=4)
        out += digits[(v >> shift) & 0x0f];
    return out;
}

inline std::string hex8(std::uint8_t v) { return hex_digits(v, 2); }
inline std::string hex16(std::uint16_t v) { return hex_digits(v, 4); }
inline std::string hex32(std::uint32_t v) { return hex_digits(v, 8); }