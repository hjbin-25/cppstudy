//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch8/chunks.h"
#include "hexdump.h"

#include <cstddef>
#include <iostream>
#include <span>
#include <vector>

int main() {
    std::vector<std::byte> data = {std::byte{0x01}, std::byte{0x02}, std::byte{0x03}, std::byte{0x04}, std::byte{0x05}, std::byte{0x06}, std::byte{0x07}};

    std::vector<std::span<const std::byte>> a = split_every(data, 3);
    std::vector<std::span<const std::byte>> b = split_every(data, 1);
    std::vector<std::span<const std::byte>> c = split_every(data, 0);

    for (auto& v : a)
        std::cout << "[" << to_hex(v.data(), v.size()) << "]\n";
    std::cout << "\n";
    for (auto& v : b)
        std::cout << "[" << to_hex(v.data(), v.size()) << "]\n";
    std::cout << "\n";
    for (auto& v : c)
        std::cout << "[" << to_hex(v.data(), v.size()) << "]\n";

    std::cout << "\n";

    std::vector<std::span<const std::byte>> d = split_sizes(data, {2, 2});
    std::vector<std::span<const std::byte>> e = split_sizes(data, {5, 10});
    std::vector<std::span<const std::byte>> f = split_sizes(data, {0, 7});

    for (auto& v : d)
        std::cout << "[" << to_hex(v.data(), v.size()) << "]\n";
    std::cout << "\n";
    for (auto& v : e)
        std::cout << "[" << to_hex(v.data(), v.size()) << "]\n";
    std::cout << "\n";
    for (auto& v : f)
        std::cout << "[" << to_hex(v.data(), v.size()) << "]\n";

    std::vector<std::span<const std::byte>> part = split_every(data, 2);
    std::cout << "borrow: " << (part[1].data() == data.data() + 2) << "\n";
}