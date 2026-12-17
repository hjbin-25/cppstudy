//
// Created by Hwang JeongBin on 12/17/26.
//

#include <iostream>
#include <string>

template <typename T>
T max_of(T a, T b) {
    return (a > b) ? a : b;
}

int main() {
    std::cout << max_of(3, 7) << '\n';
    std::cout << max_of(2.5, 1.0) << '\n';
    std::cout << max_of<double>(3, 2.5) << '\n';
    std::string a = "apple";
    std::string b = "banana";
    std::cout << max_of(a, b) << '\n';
    // std::cout << max_of(3, 2.5) << '\n';
}