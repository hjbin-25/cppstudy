//
// Created by Hwang JeongBin on 12/7/26.
//

#include "connection_v3.h"
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<v3::Connection> pool;
    v3::Connection& first = pool.emplace_back("/dev/null", "first", 1024);
    std::size_t cap = pool.capacity();

    while (pool.size() <= cap)
        pool.emplace_back("/dev/null", "user", 1024);
    first.enqueue("hello");
    std::cout << "queued=" << first.queued_bytes() << "\n";
}