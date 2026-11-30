//
// Created by 황정빈 on 11/30/26.
//

#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<int> v;
    std::cout << "start: size=" << v.size() << " capacity=" << v.capacity() << "\n";

    const int* last_data = v.data();

    for (int i = 0; i < 20; ++i) {
        v.push_back(i);
        if (v.data() != last_data) {
            std::cout << "realloc at size=" << v.size() << " capacity=" << v.capacity() << "\n";
            last_data = v.data();
        }
    }
}