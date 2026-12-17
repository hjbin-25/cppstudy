//
// Created by Hwang JeongBin on 12/17/26.
//

#pragma once

#include <array>
#include <cassert>
#include <cstddef>

template <typename T, std::size_t N>
class FixedBuf {
public:
    bool push(const T& v);
    const T& operator[](std::size_t i) const;

    std::size_t size() const { return items_.size(); }
    static constexpr std::size_t capacity() { return N; }


private:
    std::array<T, N> items_{};
    std::size_t size_ = 0;
};

template <typename T, std::size_t N>
bool FixedBuf<T, N>::push(const T& v) {
    if (size_ >= N)
        return false;
    items_[size_++] = v;
    return true;
}

template <typename T, std::size_t N>
const T& FixedBuf<T, N>::operator[](std::size_t i) const {
    assert(i < size_);
    return items_[i];
}