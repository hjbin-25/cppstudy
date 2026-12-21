//
// Created by Hwang JeongBin on 12/22/26.
//

#include "ch8/strong_id.h"

#include <cstdint>

struct PlayerTag;
using PlayerId = StrongId<PlayerTag>;

std::uint32_t next_raw(std::uint32_t id) {
    return id + 1;
}

PlayerId next_id(PlayerId id) {
    return PlayerId{id.value() + 1};
}

int main() {
    return static_cast<int>(next_raw(1) + next_id(PlayerId{1}).value()) - 4;
}