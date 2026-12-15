//
// Created by Hwang JeongBin on 12/15/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <vector>

std::uint32_t read_u32_unchecked(std::span<std::byte> data, std::size_t pos) {
    const std::byte *p = data.data() + pos;
    return (std::to_integer<std::uint32_t>(p[0]) << 24)
         | (std::to_integer<std::uint32_t>(p[1]) << 16)
         | (std::to_integer<std::uint32_t>(p[2]) << 8)
         |  std::to_integer<std::uint32_t>(p[3]);
}

int main() {
    std::vector<std::byte> payload = {std::byte{0x00}, std::byte{0x2a}};
    std::cout << "payload size = " << payload.size() << std::endl;
    std::uint32_t id = read_u32_unchecked(payload, 0);
    std::cout << "id = " << id << std::endl;
}