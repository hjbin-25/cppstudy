//
// Created by 황정빈 on 11/30/26.
//

#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::cout << std::boolalpha;
    std::vector<int> v;
    v.reserve(10);
    std::cout << "size=" << v.size() << " capacity>=10: " << (v.capacity() >= 10) << "\n";

    const int *before = v.data();
    for (int i = 0; i < 10; ++i)
        v.push_back(i);
    std::cout << "after 10 push_back, same buffer: " << (v.data() == before) << "\n";

    v.push_back(10);
    std::cout << "size=" << v.size() << "\n";

    v.clear();
    std::cout << "after clear: size=" << v.size() << " capacity>=11: " << (v.capacity() >= 11) << "\n";
}

// size=0 capacity>=10: true
// after 10 push_back, same buffer: true
// size=11
// after clear: size=0 capacity>=11 true