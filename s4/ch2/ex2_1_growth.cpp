//
// Created by 황정빈 on 11/30/26.
//

#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;
    std::size_t v_before = v.capacity();
    std::size_t v_resize_count = 0;

    for (int i = 0; i < 1000; ++i) {
        v.push_back(i);
        if (v.capacity() != v_before) {
            std::cout << v_before << " -> " << v.capacity() << "\n";
            v_before = v.capacity();
            v_resize_count++;
        }
    }
    std::cout << "resize_count=" << v_resize_count << "\n";

    std::vector<int> w;
    w.reserve(1000);
    std::size_t w_before = w.capacity();
    std::size_t w_resize_count = 0;

    for (int i = 0; i < 1000; ++i) {
        w.push_back(i);
        if (w.capacity() != w_before) {
            std::cout << w_before << " -> " << w.capacity() << "\n";
            w_before = w.capacity();
            w_resize_count++;
        }
    }
    std::cout << "resize_count=" << w_resize_count << "\n";
}