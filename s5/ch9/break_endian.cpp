//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch9/framer.h"
#include "ch9/packet.h"
#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <span>
#include <vector>
#include <optional>

void write_16_le(std::vector<std::byte>& out, std::uint16_t v) {
    out.push_back(static_cast<std::byte>(v & 0xff));
    out.push_back(static_cast<std::byte>((v >> 8) & 0xff));
}

void write_32_le(std::vector<std::byte>& out, std::uint32_t v) {
    out.push_back(static_cast<std::byte>(v & 0xff));
    out.push_back(static_cast<std::byte>((v >> 8) & 0xff));
    out.push_back(static_cast<std::byte>((v >> 16) & 0xff));
    out.push_back(static_cast<std::byte>((v >> 24) & 0xff));
}

int main() {
    std::vector<std::byte> le_payload;
    write_32_le(le_payload, 42);
    write_16_le(le_payload, static_cast<std::uint16_t>(-1));
    write_16_le(le_payload, 5);
    std::vector<std::byte> frame1 = make_frame(kTypeMove, le_payload);
    std::cout << "frame1: " << to_hex(frame1) << "\n";

    Framer framer1;
    framer1.feed(frame1);
    std::optional<FrameView> f = framer1.next();
    if (f) {
        std::optional<MovePacket> m = decode_move(f->payload);
        if (m)
            std::cout << "decoded id=" << m->player_id << " x=" << m->x << " y=" << m->y << "\n";
    }

    std::vector<std::byte> frame2;
    write_16_le(frame2, 2);
    write_16_le(frame2, kTypeMove);
    frame2.insert(frame2.end(), le_payload.begin(), le_payload.end());
    std::cout << "frame2: " << to_hex(frame2) << "\n";

    Framer framer2;
    framer2.feed(frame2);
    std::optional<FrameView> g = framer2.next();
    std::cout << "frame: " << g.has_value() << " broken: " << framer2.broken() << "\n";
}