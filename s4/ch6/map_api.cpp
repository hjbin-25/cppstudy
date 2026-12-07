//
// Created by Hwang JeongBin on 12/7/26.
//

#include <iostream>
#include <string>
#include <unordered_map>
#include <utility>

int main() {
    std::cout << std::boolalpha;

    std::unordered_map<int, std::string> peers;

    std::pair<std::unordered_map<int, std::string>::iterator, bool> r1 = peers.try_emplace(3, "alice");
    std::pair<std::unordered_map<int, std::string>::iterator, bool> r2 = peers.try_emplace(4, "bob");
    std::cout << "r1.inserted=" << r1.second << " r2.inserted=" << r2.second
              << " peers[3]=" << peers.at(3) << "\n";

    std::pair<std::unordered_map<int, std::string>::iterator, bool> r3 = peers.insert_or_assign(3, "alice2");
    std::cout << "r3.inserted=" << r3.second << " peers[3]=" << peers.at(3) << "\n";

    std::unordered_map<int, std::string>::iterator it = peers.find(3);
    if (it != peers.end())
        std::cout << "found key=" << it->first << " value=" << it->second << "\n";
    std::cout << "erase(3)=" << peers.erase(3) << " erase(3)=" << peers.erase(3) << "\n";
}

// r1.inserted=true r2.inserted=true peers[3]=alice
// r3.inserted=false peers[3]=alice2
// found key=3 value=alice2
// erase(3)=1 erase(3)=0