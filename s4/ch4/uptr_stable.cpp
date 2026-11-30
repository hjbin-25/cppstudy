//
// Created by 황정빈 on 11/30/26.
//

#include "base/connection.h"
#include <cstddef>
#include <iostream>
#include <memory>
#include <vector>

int main() {
    std::cout << std::boolalpha;

    std::vector<std::unique_ptr<Connection>> conns;
    Connection& first = *conns.emplace_back(std::make_unique<Connection>("/dev/null", "alice"));
    std::cout << "first: " << first.peer() << "\n";

    std::size_t cap = conns.capacity();
    while (conns.size() <= cap)
        conns.emplace_back(std::make_unique<Connection>("/dev/null", "user"));

    std::cout << "first fd valid: " << (first.fd() >= 0) << "\n";
    std::cout << "first again: " << first.peer() << "\n";
}

// first: alice
// first fd valid: true
// first again: alice