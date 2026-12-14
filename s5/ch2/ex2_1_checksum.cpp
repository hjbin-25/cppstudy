//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>

std::uint8_t checksum8(const std::uint8_t* data, std::size_t n) {
    std::uint8_t sum{0};
    for (std::size_t i = 0; i < n; ++i)
        sum = static_cast<std::uint8_t>(sum + data[i]);
    return sum;
}

std::uint32_t sum32(const std::uint8_t* data, std::size_t n) {
    std::uint32_t sum{0};
    for (std::size_t i = 0; i < n; ++i)
        sum = static_cast<std::uint32_t>(sum + data[i]);
    return sum;
}

//                               0001 0000
//                               0010 0000
//                               1111 0000
//                               1000 0000
//                               0000 0001

// 0000 0000 0000 0000 0000 0001 1010 0001 -> 417
//                               1010 0001 -> 161

// 0001 0000 -> 16

int main() {
    std::uint8_t packet[] = { 0x10, 0x20, 0xf0, 0x80, 0x01 };
    std::cout << "checksum8 = " << static_cast<unsigned>(checksum8(packet, std::size(packet))) << "\n";
    std::cout << "sum32 = " << sum32(packet, std::size(packet)) << "\n";
    std::cout << "first byte = " << static_cast<unsigned>(packet[0]) << "\n";
}