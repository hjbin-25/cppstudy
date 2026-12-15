//
// Created by Hwang JeongBin on 12/15/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <vector>

std::uint8_t checksum(std::span<const std::uint8_t> bytes) {
    std::uint8_t s = std::uint8_t{0};
    for (std::uint8_t b : bytes)
        s = static_cast<std::uint8_t>(s + b);

    return s;
}

int main() {
    std::uint8_t packet[] = {0x10, 0x20, 0xf0, 0x80, 0x01};
    std::vector<std::uint8_t> vec(packet, packet + 5);

    std::span<const std::uint8_t> view = packet;

    std::cout << static_cast<unsigned>(checksum(packet)) << "\n";
    std::cout << static_cast<unsigned>(checksum(vec)) << "\n";
    std::cout << static_cast<unsigned>(checksum(view.subspan(2))) << "\n";
    std::cout << static_cast<unsigned>(checksum(view.first(0))) << "\n";
}