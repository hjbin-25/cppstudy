//
// Created by Hwang JeongBin on 12/7/26.
//

#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::cout << std::boolalpha;

    std::unordered_map<int, std::string> peers;
    peers.try_emplace(3, "alice");
    peers.try_emplace(4, "bob");
    std::cout << "size=" << peers.size() << std::endl;

    if (peers[7].empty())
        std::cout << "fd 7 has no peer\n";
    std::cout << "size=" << peers.size() << std::endl;

    std::unordered_map<int, std::string>::iterator it = peers.find(8);

    std::cout << "find(8) found: " << (it != peers.end()) << "\n";
    std::cout << "contains(7): " << peers.contains(7) << "\n";
    std::cout << "size=" << peers.size() << "\n";
}

// size=2
// fd 7 has no peer
// size=3
// find(8) found: false
// contains(7): true
// size=3