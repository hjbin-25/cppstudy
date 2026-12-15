//
// Created by Hwang JeongBin on 12/15/26.
//

#include <cstddef>
#include <iostream>
#include <span>
#include <vector>

int main() {
    std::vector<int> v;
    v.reserve(8);
    v.push_back(1);
    v.push_back(2);

    std::span<const int> s = v;
    const int* before = v.data();
    v.push_back(3);

    std::cout << "same buffer: " << (v.data() == before) << "\n";
    std::cout << "v.size()=" << v.size() << " s.size()=" << s.size() << "\n";
    std::cout << "s[1]=" << s[1] << "\n";
}