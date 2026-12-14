//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstdint>
#include <iostream>

int main() {
    char buf[2] = { 0x01, static_cast<char>(0x80) };

    std::uint16_t wrong = static_cast<std::uint16_t>(buf[0] << 8 | buf[1]);
    std::cout << "wrong = " << wrong << "\n";

    unsigned char b0 = static_cast<unsigned char>(buf[0]);
    unsigned char b1 = static_cast<unsigned char>(buf[1]);
    std::uint16_t right = static_cast<std::uint16_t>((b0 << 8) | b1);
    std::cout << "right = " << right << "\n";
}