//
// Created by Hwang JeongBin on 12/22/26.
//

#include "ch9/packet.h"

#include <cstdint>


bool other_knows(std::uint16_t type) {
    return is_known_type(type);
}