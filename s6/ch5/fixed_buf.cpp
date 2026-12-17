//
// Created by Hwang JeongBin on 12/17/26.
//

#include "ch5/fixed_buf.h"

#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <type_traits>

int main() {
    FixedBuf<int, 3> b;
    for (int v : {10, 20, 30, 40}) {
        bool ok = b.push(v);
        std::cout << v << (ok ? " ok" : " full") << "\n";
    }
    std::cout << b.size() << "/" << b.capacity() << " " << b[2]  << "\n";
    std::cout << sizeof(FixedBuf<int, 3>) << ' ' << sizeof(FixedBuf<std::uint8_t, 3>) << '\n';

    static_assert(!std::is_same_v<FixedBuf<int, 3>, FixedBuf<int, 4>>);
}