//
// Created by 황정빈 on 11/30/26.
//

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> v{"alice", "bob", "carol"};
    std::string& bob = v[1];

    v.erase(v.begin());

    std::cout << "bob ref now: " << bob << "\n";
    std::cout << "size=" << v.size() << "\n";
}

// bob ref now: carol
// size=2