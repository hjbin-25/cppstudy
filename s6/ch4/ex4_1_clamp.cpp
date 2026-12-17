//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cassert>
#include <iostream>

template <typename T>
T clamp_to(T v, T lo, T hi) {
    assert(lo <= hi);

    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

int main() {
    std::cout << clamp_to(15,0, 10) << " " << clamp_to(-3, 0, 10) << " " << clamp_to(0.25, 0.0, 1.0) << "\n";
    std::cout << clamp_to<double>(5, 0, 2.5) << "\n";
}