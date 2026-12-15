//
// Created by Hwang JeongBin on 12/15/26.
//

#include <cstddef>
#include <iostream>
#include <span>
#include <vector>

int main() {
    std::vector<std::byte> buf(4, std::byte{1});
    std::span<const std::byte> view = buf;

    for (int i = 0; i < 100; ++i)
        buf.push_back(std::byte{2});

    std::cout << "view.size() = " << view.size() << "\n";
    std::cout << std::to_integer<int>(view[0]) << std::endl;
}