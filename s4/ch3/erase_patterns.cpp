//
// Created by 황정빈 on 11/30/26.
//

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

void print(const char* label, const std::vector<int>& v) {
    std::cout << label << ":";
    for (int x : v)
        std::cout << " " << x;
    std::cout << "\n";
}

int main() {
    std::vector<int> a{1, 2, 2, 3, 4};
    for (std::vector<int>::iterator it = a.begin(); it != a.end();) {
        if (*it % 2 == 0)
            a.erase(it);
        else
            ++it;
    }
    print("loop    ", a);

    std::vector<int> b{1, 2, 2, 3, 4};
    std::size_t removed = std::erase_if(b, [](int x) { return x % 2 == 0; });
    print("erase_if", b);
    std::cout << "removed=" << removed << "\n";

    std::vector<int> c{1, 2, 2, 3, 4};
    std::vector<int>::iterator new_end = std::remove_if(c.begin(), c.end(),
        [](int x) { return x % 2 == 0; });
    std::cout << "after remove_if: size=" << c.size() << "\n";
    c.erase(new_end, c.end());
    print("remove+erase", c);
}

// loop    : 1 3
// erase_if: 1 3
// removed=3
// after remove_if: size=5
// remove+erase: 1 3