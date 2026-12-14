//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::string text(70000, 'x');
    std::uint16_t len = text.size();
    std::cout << "len field = " << len << "\n";

    int delta = -1;
    std::size_t pos = 10;
    pos = pos + delta;
    std::cout << "pos = " << pos << "\n";

    std::size_t n = delta;
    std::cout << "n = " << n << "\n";
}