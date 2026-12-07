//
// Created by Hwang JeongBin on 12/7/26.
//

#include <cstddef>
#include <iostream>
#include <unordered_map>
#include <string>
#include <utility>

int main() {
    std::unordered_map<int, std::string> m;
    for (int i = 0; i < 10; ++i)
        m.try_emplace(i, "user" + std::to_string(i));

    for (std::unordered_map<int, std::string>::iterator it = m.begin(); it != m.end();) {
        if (it->first % 2 == 0)
            it = m.erase(it);
        else
            ++it;
    }
    std::cout << "after loop: size=" << m.size() << "\n";

    std::size_t removed = std::erase_if(m, [](const std::pair<const int, std::string>& kv) {
        return kv.first > 5;
    });

    std::cout << "erase_if removed=" << removed << " size=" << m.size() << "\n";
    std::cout << std::boolalpha << "contains 1,3,5: " << m.contains(1) << "," << m.contains(3) << "," << m.contains(5) << "\n";
}

// after loop: size=5
// erase_if removed=2 size=3
// contains 1,3,5 = true,true,true