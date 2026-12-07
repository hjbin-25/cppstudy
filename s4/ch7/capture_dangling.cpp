//
// Created by Hwang JeongBin on 12/7/26.
//

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> names{"alice, long enough to live on the heap", "bob"};
    const std::string& first = names[0];
    auto is_first = [&first](const std::string s) { return s == first; };

    std::size_t cap = names.capacity();
    while (names.size() <= cap)
        names.push_back("user");

    std::cout << std::count_if(names.begin(), names.end(), is_first) << "\n";
}