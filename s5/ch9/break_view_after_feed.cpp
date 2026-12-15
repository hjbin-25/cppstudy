//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch9/framer.h"
#include "ch9/packet.h"
#include "hexdump.h"

#include <cstddef>
#include <iostream>
#include <optional>
#include <span>
#include <vector>

int main() {
    std::vector<std::byte> first = encode(MovePacket{1, 1, 1});
    std::vector<std::byte> second = encode(MovePacket{2, 2, 2});

    Framer framer;
    framer.feed(first);
    std::optional<FrameView> f = framer.next();
    if (!f) return 1;
    std::cout << "view:          " << to_hex(f->payload) << std::endl;

    framer.feed(second);
    std::cout << "after small:   " << to_hex(f->payload) << std::endl;

    std::vector<std::byte> big(4096, std::byte{0});
    framer.feed(big);
    std::cout << "after big:     " << to_hex(f->payload) << std::endl;
}