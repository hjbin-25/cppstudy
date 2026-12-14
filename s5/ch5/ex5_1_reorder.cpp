//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>

struct PlayerA {
    bool online;
    std::uint64_t last_seen;
    std::uint16_t level;
    std::uint32_t id;
    std::uint8_t zone;
};

struct PlayerB {
    std::uint64_t last_seen;
    std::uint32_t id;
    std::uint16_t level;
    std::uint8_t zone;
    bool online;
};

// main두 구조체의 sizeof/alignof와 PlayerA의 멤버 offset을 찍는다

int main() {
    std::cout << "PlayerA\n";
    std::cout << "1. sizeof = " << sizeof(PlayerA) << "\n";
    std::cout << "2. alignof = " << alignof(PlayerA) << "\n";
    std::cout << "3. offsetof\n";
    std::cout << "   online = " << offsetof(PlayerA, online) << "\n";
    std::cout << "   last_seen = " << offsetof(PlayerA, last_seen) << "\n";
    std::cout << "   level = " << offsetof(PlayerA, level) << "\n";
    std::cout << "   id = " << offsetof(PlayerA, id) << "\n";
    std::cout << "   zone = " << offsetof(PlayerA, zone) << "\n";

    std::cout << "\nPlayerB\n";
    std::cout << "1. sizeof = " << sizeof(PlayerB) << "\n";
    std::cout << "2. alignof = " << alignof(PlayerB) << "\n";
    std::cout << "3. offsetof\n";
    std::cout << "   last_seen = " << offsetof(PlayerB, last_seen) << "\n";
    std::cout << "   id = " << offsetof(PlayerB, id) << "\n";
    std::cout << "   level = " << offsetof(PlayerB, level) << "\n";
    std::cout << "   zone = " << offsetof(PlayerB, zone) << "\n";
    std::cout << "   online = " << offsetof(PlayerB, online) << "\n";
}