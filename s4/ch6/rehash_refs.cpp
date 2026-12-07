//
// Created by Hwang JeongBin on 12/7/26.
//

#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_map<int, std::string> m;
    m.try_emplace(1, "alice, long enough to live on the heap");
    std::string& alice = m.at(1);
    std::size_t bucket_before = m.bucket_count();

    for (int i = 2; i < 1000; ++i)
        m.try_emplace(i, "user");

    std::cout << std::boolalpha;
    std::cout << "rehashed: " << (m.bucket_count() != bucket_before) << "\n";

    std::cout << "alice ref: " << alice << "\n";
    std::cout << "same object: " << (&m.at(1) == &alice) << "\n";
}

// rehashed: true
// alice ref: alice, long enough to live on the heap
// same object: true