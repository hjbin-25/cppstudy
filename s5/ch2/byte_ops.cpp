//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <iostream>

int main() {
    std::byte b{0xab};

    std::byte hi = b >> 4;
    std::byte lo = b & std::byte{0x0f};
    std::cout << std::to_integer<int>(hi) << " " << std::to_integer<int>(lo) << "\n";

    std::byte z = static_cast<std::byte>(300 & 0xff);
    std::cout << static_cast<unsigned>(z) << "\n";
}