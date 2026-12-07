//
// Created by Hwang JeongBin on 12/7/26.
//

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> names{"alice", "bob", "carol", "bob"};
    std::string target = "bob";

    std::size_t hits = 0;
    std::for_each(names.begin(), names.end(), [&](const std::string& s) {
        if (s == target)
            ++hits;
    });
    std::cout << "[&] hits=" << hits << "\n";

    auto is_target_copy = [=](const std::string& s) { return s == target; };
    auto is_target_ref = [&target](const std::string& s) { return s == target; };

    target = "alice";
    std::cout << "[=] count=" << std::count_if(names.begin(), names.end(), is_target_copy) << "\n";
    std::cout << "[&target] count=" << std::count_if(names.begin(), names.end(), is_target_ref) << "\n";
}

// [&] hits=2
// [=] count=2
// [&target] count=1