//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cstdint>
#include <iostream>
#include <span>
#include <vector>

template <typename T>
struct WireName {
    static constexpr const char* value = "unknown";
};

template <>
struct WireName<std::uint16_t> {
    static constexpr const char* value = "u16";
};

template <>
struct WireName<std::uint32_t> {
    static constexpr const char* value = "u32";
};

template <typename T>
void describe(T) {
    std::cout << WireName<T>::value << " " << sizeof(T) << "\n";
}

int main() {
    describe(std::uint16_t{5});
    describe(std::uint32_t{5});
    describe(3.0);

    std::vector v{1, 2, 3};
    int arr[4] = {1, 2, 3, 4};
    std::span s(arr);
    std::cout << v.size() << " " << s.size() << "\n";
}