//
// Created by Hwang JeongBin on 12/14/26.
//

#include <iostream>

int store_and_read(int* i, float* f) {
    *i = 1;
    *f = 0.0f;
    return *i;
}

int main() {
    int x = 0;
    int r = store_and_read(&x, reinterpret_cast<float*>(&x));
    std::cout << "r = " << r << "\n";
}