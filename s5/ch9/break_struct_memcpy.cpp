//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch9/packet.h"
#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <optional>
#include <vector>

struct MoveWirePadded {
    std::int16_t x;
    std::uint32_t player_id;
    std::int16_t y;
};

struct MoveWireNoPad {
    std::uint32_t player_id;
    std::int16_t x;
    std::int16_t y;
};

void try_decode(const char* name, const std::vector<std::byte>& payload) {
    std::cout << name << ": size=" << payload.size() << " [" << to_hex(payload) << "]\n";
    std::optional<MovePacket> m = decode_move(payload);
    if (m)
        std::cout << "  decoded: id=" << m->player_id << " x=" << m->x << " y=" << m->y << "\n";
    else
        std::cout << "  decode failed\n";
}

int main() {
    MoveWirePadded a;
    std::memset(&a, 0, sizeof a);
    a.x = -1;
    a.player_id = 42;
    a.y = 5;
    std::vector<std::byte> pa(sizeof a);
    std::memcpy(pa.data(), &a, sizeof a);
    try_decode("padded", pa);

    MoveWireNoPad b;
    b.player_id = 42;
    b.x = -1;
    b.y = 5;
    std::vector<std::byte> pb(sizeof b);
    std::memcpy(pb.data(), &b, sizeof b);
    try_decode("no pad", pb);
}