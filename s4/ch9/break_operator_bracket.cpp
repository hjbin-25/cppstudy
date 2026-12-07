//
// Created by Hwang JeongBin on 12/7/26.
//

#include "connection_v3.h"
#include <iostream>
#include <memory>
#include <unordered_map>
#include <utility>

#include "base/connection.h"

int main() {
    std::unordered_map<int, std::unique_ptr<v3::Connection>> m;
    std::unique_ptr<v3::Connection> c = std::make_unique<v3::Connection>("/dev/null", "alice", 1024);
    int fd = c->fd();
    m.try_emplace(fd, std::move(c));

    int unknown = fd + 100;
    std::cout << "size=" << m.size() << std::endl;
    v3::Connection* p = m[unknown].get();
    std::cout << std::boolalpha << "p is null: " << (p == nullptr) << " size=" << m.size() << std::endl;
    std::cout << m[unknown]->peer() << "\n";
}

// size=1
// p is null: true size=2
// 
