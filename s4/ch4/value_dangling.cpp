//
// Created by 황정빈 on 11/30/26.
//

#include "base/connection.h"
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<Connection> conns;
    Connection& first = conns.emplace_back("/dev/null", "alice");
    std::cout << "first: " << first.peer() << std::endl;

    std::size_t cap = conns.capacity();
    while (conns.size() <= cap)
        conns.emplace_back("/dev/null", "user");

    std::cout << "first fd: " << first.fd() << "\n";
}