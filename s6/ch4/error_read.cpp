//
// Created by Hwang JeongBin on 12/17/26.
//

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

template <typename T>
T max_of(T a, T b) {
    return (a > b) ? a : b;
}

template <typename T>
T largest(const std::vector<T>& v) {
    T best = v[0];
    for (T t : v)
        best = max_of(best, t);
    return best;
}

struct Point {
    int x;
    int y;
};

int main() {
    std::vector<int> nums{3, 9, 4};
    std::cout << largest(nums) << "\n";

    std::vector<Point> pts{{1, 2}, {3, 4}};
    // std::cout << largest(pts) << "\n";
    // std::sort(pts.begin(), pts.end());
    std::cout << pts.size() << "\n";
}