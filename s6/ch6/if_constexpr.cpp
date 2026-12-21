//
// Created by Hwang JeongBin on 12/21/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <type_traits>

template <typename T>
std::size_t wire_size(const T& v) {
    if constexpr (std::is_integral_v<T>)
        return sizeof(T);
    else
        return 2 + v.size();
}

int main() {
    std::cout << wire_size(std::uint32_t{7}) << ' ' << wire_size(std::int16_t{-1}) << ' '
              << wire_size(std::string("hello")) << '\n';
}