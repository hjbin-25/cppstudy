//
// Created by Hwang JeongBin on 12/29/26.
//

#pragma once

#include <cstddef>
#include <cstdint>

struct Player {
    std::uint32_t id;
#ifdef WITH_NAME
    char name[16];
#endif
};

std::size_t player_size_in_library();