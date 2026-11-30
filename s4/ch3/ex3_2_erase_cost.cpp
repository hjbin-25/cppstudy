//
// Created by 황정빈 on 11/30/26.
//

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <vector>

std::vector<int> make(const std::size_t n) {
    std::vector<int> v;
    v.reserve(n);
    for (std::size_t i = 0; i < n; ++i)
        v.push_back(static_cast<int>(i));
    return v;
}

int main() {
    const std::size_t n = 100000;
    std::vector<int> v1 = make(n);

    std::chrono::steady_clock::time_point t0 = std::chrono::steady_clock::now();
    for (std::vector<int>::iterator it = v1.begin(); it != v1.end();) {
        if (*it % 2 == 0)
            it = v1.erase(it);
        else
            ++it;
    }
    std::chrono::steady_clock::time_point t1 = std::chrono::steady_clock::now();
    std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count() << " ms\n";

    std::vector<int> v2 = make(n);

    std::chrono::steady_clock::time_point t2 = std::chrono::steady_clock::now();
    std::erase_if(v2, [](int x) { return x % 2 == 0; });
    std::chrono::steady_clock::time_point t3 = std::chrono::steady_clock::now();
    std::cout << std::chrono::duration_cast<std::chrono::milliseconds>(t3 - t2).count() << " ms\n";
}