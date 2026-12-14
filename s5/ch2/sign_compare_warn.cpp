//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::vector<int> v{ 1, 2, 3 };
    int i = -1;
    if (i < v.size())
        std::cout << "-1 < 3\n";
    else
        std::cout << "-1 >= 3 ?!\n";
}