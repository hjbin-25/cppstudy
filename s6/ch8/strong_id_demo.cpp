//
// Created by Hwang JeongBin on 12/21/26.
//

#include "ch8/strong_id.h"

#include <cstdint>
#include <iostream>
#include <type_traits>

struct PlayerTag;
struct RoomTag;
using PlayerId = StrongId<PlayerTag>;
using RoomId = StrongId<RoomTag>;

static_assert(sizeof(PlayerId) == sizeof(std::uint32_t));
static_assert(sizeof(RoomId) == sizeof(std::uint32_t));
static_assert(std::is_trivially_copyable_v<PlayerId>);
static_assert(!std::is_same_v<PlayerId, RoomId>);

void join(PlayerId p, RoomId r) {
    std::cout << "player " << p.value() << " -> room " << r.value() << '\n';
}

int main() {
    PlayerId p{42};
    RoomId r{7};
    join(p, r);
    // join(r, p);
    // PlayerId q = 42;
    // bool same = (p == r);
    std::cout << std::boolalpha << (p == PlayerId{42}) << '\n';
}