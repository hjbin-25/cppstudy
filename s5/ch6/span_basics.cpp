//
// Created by Hwang JeongBin on 12/15/26.
//

#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <vector>

std::size_t count_zero(std::span<const std::byte> bytes) {
    std::size_t n = 0;
    for (std::byte b : bytes)
        if (b == std::byte{0}) ++ n;
    return n;
}

int main() {
    std::byte arr[4] = {std::byte{0}, std::byte{1}, std::byte{0}, std::byte{2}};
    std::vector<std::byte> vec(6);
    vec[5] = std::byte{9};

    std::cout << count_zero(arr) << '\n';
    std::cout << count_zero(vec) << '\n';

    std::span<const std::byte> all = vec;
    std::span<const std::byte> tail = all.subspan(4);
    std::cout << tail.size() << " [" << to_hex(tail) << "]\n";
    std::cout << all.first(2).size() << " " << all.last(1).size() << '\n';

    std::uint32_t x = 0;
    std::span<const std::byte> xb = std::as_bytes(std::span<const std::uint32_t>(&x, 1));
    std::cout << "as_bytes size = " << xb.size() << "\n";
}