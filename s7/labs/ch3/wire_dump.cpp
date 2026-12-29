//
// Created by Hwang JeongBin on 12/29/26.
//

#include "hex/hex.h"
#include "proto/packet.h"

#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::vector<std::byte> frame = encode(MovePacket{PlayerId{42}, 10, -5});
    print_hex(std::cout, frame);
}