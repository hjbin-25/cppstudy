//
// Created by Hwang JeongBin on 12/15/26.
//

#include "hexdump.h"

#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<std::byte> a(4);
    a.push_back(std::byte{0x01});
    std::cout << "a: size=" << a.size() << " [" << to_hex(a) << "]\n";

    std::vector<std::byte> b;
    b.reserve(4);
    b.push_back(std::byte{0x01});
    std::cout << "b: size=" << b.size() << " [" << to_hex(b) << "]\n";
}