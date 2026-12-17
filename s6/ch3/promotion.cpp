//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cstdint>
#include <iostream>
#include <type_traits>

int main() {
    std::uint8_t a = 200;
    std::uint8_t b = 100;

    auto sum = a + b;
    static_assert(std::is_same_v<decltype(sum), int>);
    std::uint8_t wrapped = a + b;
    std::cout << sum << " " << static_cast<int>(wrapped) << '\n';

    std::uint8_t letter = 65;
    std::cout << letter << " " << static_cast<int>(letter) << " " << +letter << '\n';
}