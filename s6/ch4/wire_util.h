//
// Created by Hwang JeongBin on 12/17/26.
//

#pragma once

#include <cstdint>

inline bool is_even(std::uint32_t v) {
    return v % 2 == 0;
}

template <typename T>
T twice (T v) {
    return v + v;
}