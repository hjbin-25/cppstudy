//
// Created by 황정빈 on 11/30/26.
//

#include <iostream>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 2, 3};

    for (std::vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
        if (*it % 2 == 0)
            v.erase(it);
    }

    for (int x : v)
        std::cout << x << " ";
    std::cout << "\n";
}

// 1 2 3