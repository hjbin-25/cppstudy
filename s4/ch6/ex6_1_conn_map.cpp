//
// Created by Hwang JeongBin on 12/7/26.
//

#include "base/connection.h"
#include <iostream>
#include <memory>
#include <unordered_map>
#include <utility>

using ConnMap = std::unordered_map<int, std::unique_ptr<Connection>>;

void add(ConnMap& m, const char* pear) {
    std::unique_ptr<Connection> p = std::make_unique<Connection>("/dev/null", pear);
    int fd = p->fd();
    m.try_emplace(fd, std::move(p));
}

const Connection* find_conn(const ConnMap& m, int fd) {
    ConnMap::const_iterator it = m.find(fd);

    if (it == m.end())
        return nullptr;
    return it->second.get();
}

int main() {
    // alice, bob을 add → size → find_conn(m, -1) → size → m[-1] == nullptr인지 → size
    ConnMap m;
    add(m, "alice");
    add(m, "bob");
    std::cout << "size=" << m.size() << "\n";

    std::cout << "find_conn(-1): " << (find_conn(m, -1) == nullptr ? "null" : "found") << "\n";
    std::cout << "size=" << m.size() << "\n";

    std::cout << std::boolalpha << "(m[-1] == nullptr)=" << (m[-1] == nullptr) << "\n";

    std::cout << "size=" << m.size() << "\n";
}