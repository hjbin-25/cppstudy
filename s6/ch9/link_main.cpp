//
// Created by Hwang JeongBin on 12/22/26.
//

#include "ch9/packet.h"

#include <cstdint>
#include <iostream>

bool other_knows(std::uint16_t type);

int main() {
    std::cout << is_known_type(kTypeMove) << ' ' << other_knows(3) << '\n';

    std::vector<std::byte> big(kMaxPayload + 1);
}