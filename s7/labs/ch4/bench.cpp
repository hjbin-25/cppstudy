//
// Created by Hwang JeongBin on 12/30/26.
//

#include "proto/framer.h"
#include "proto/packet.h"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <vector>

int main() {
    constexpr int kFrames = 500'000;

    const std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();

    std::int64_t sum = 0;
    Framer framer;
    for (int i = 0; i < kFrames; ++i) {
        const std::int16_t x = static_cast<std::int16_t>(i % 1000);
        const std::vector<std::byte> frame = encode(MovePacket{PlayerId{1}, x, 2});
        framer.feed(frame);
        while (std::optional<FrameView> view = framer.next()) {
            std::optional<MovePacket> move = decode_move(view->payload);
            if (move)
                sum += move->x;
        }
    }

    const std::chrono::duration<double, std::milli> elapsed =
        std::chrono::steady_clock::now() - start;
    std::cout << "sum " << sum << ", " << elapsed.count() << " ms\n";
}