//
// Created by Hwang JeongBin on 12/14/26.
//

#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>

struct MoveMsg {
    std::uint16_t type;
    std::uint32_t player_id;
    std::int16_t x;
    std::int16_t y;
};

int main() {
    MoveMsg m;
    std::memset(&m, 0xcc, sizeof m);
    m.type = 1;
    m.player_id = 42;
    m.x = -1;
    m.y = 5;

    std::byte wire[sizeof(MoveMsg)];
    std::memcpy(wire, &m, sizeof m);
    std::cout << "sizeof(MoveMsg) = " << sizeof(MoveMsg) << "\n";
    std::cout << "wire: " << to_hex(wire, sizeof wire) << "\n";
}