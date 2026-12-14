//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <utility>

int main() {
    int i = -1;
    std::size_t size = 3;

    std::cout << "cmp_less(i, size): " << std::cmp_less(i, size) << "\n";
    std::cout << "in_range<uint16_t>(70000): " << std::in_range<uint16_t>(70000) << "\n";
    std::cout << "in_range<uint16_t>(65535): " << std::in_range<uint16_t>(65535) << "\n";
    std::cout << "in_range<size_t>(i): " << std::in_range<std::size_t>(i) << "\n";
}