//
// Created by Hwang JeongBin on 12/7/26.
//

#include "connection_v3.h"
#include <iostream>
#include <memory>
#include <unordered_map>
#include <utility>

int main() {
    std::unordered_map<int, std::unique_ptr<v3::Connection>> m;
    for (int i = 0; i < 5; ++i) {
        std::unique_ptr<v3::Connection> c = std::make_unique<v3::Connection>("/dev/null", "user", 4);
        int fd = c->fd();
        m.try_emplace(fd, std::move(c));
    }
    m.begin()->second->enqueue("12345");

    for (const std::pair<const int, std::unique_ptr<v3::Connection>>& kv : m) {
        if (kv.second->overflowed())
            m.erase(kv.first);
    }

    std::cout << "size=" << m.size() << "\n";
}