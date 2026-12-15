//
// Created by Hwang JeongBin on 12/15/26.
//

#include <cstddef>
#include <iostream>
#include <span>
#include <vector>

std::vector<std::byte> make_packet() {
    return std::vector<std::byte>(16, std::byte{7});
}

int main() {
    std::span<const std::byte> p = make_packet();
    std::cout << "size = " << p.size() << std::endl;
    std::cout << std::to_integer<int>(p[0]) << std::endl;
}