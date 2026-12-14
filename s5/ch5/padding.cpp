//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>

struct Loose {
    std::uint8_t type;
    std::uint32_t id;
    std::uint8_t flag;
};

struct Tight {
    std::uint32_t id;
    std::uint8_t type;
    std::uint8_t flag;
};

int main() {
    std::cout << "alignof(uint32_t) = " << alignof(std::uint32_t) << "\n";
    std::cout << "Loose: sizeof=" << sizeof(Loose) << " alignof=" << alignof(Loose)
              << " offsets type=" << offsetof(Loose, type)
              << " id=" << offsetof(Loose, id)
              << " flag=" << offsetof(Loose, flag) << "\n";
    std::cout << "Tight: sizeof=" << sizeof(Tight) << " alignof=" << alignof(Tight)
              << " offsets id=" << offsetof(Tight, id)
              << " type=" << offsetof(Tight, type)
              << " flag=" << offsetof(Tight, flag) << "\n";
}