//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>

int main() {
    alignas(4) std::byte buf[8] = {};
    buf[1] = std::byte{0x2a};

    const std::uint32_t* p = reinterpret_cast<const std::uint32_t*>(buf + 1);
    std::cout << "before" << std::endl;
    std::uint32_t v = *p;
    std::cout << "v = " << v << std::endl;
}