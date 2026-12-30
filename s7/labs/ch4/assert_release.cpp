//
// Created by Hwang JeongBin on 12/29/26.
//

#include "proto/framer.h"
#include "proto/packet.h"

#include <cstddef>
#include <iostream>
#include <optional>
#include <vector>

int main() {
    std::vector<std::byte> payload(65'540);
    std::vector<std::byte> frame = make_frame(kTypeChat, payload);

    std::cout << "frame size: " << frame.size() << "\n";

    Framer framer;
    framer.feed(frame);
    std::optional<FrameView> view = framer.next();
    if (view)
        std::cout << "received payload: " << view->payload.size() << '\n';
}