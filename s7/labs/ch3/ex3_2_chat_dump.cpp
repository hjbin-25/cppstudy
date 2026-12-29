//
// Created by Hwang JeongBin on 12/29/26.
//

#include "hex/hex.h"

#include "proto/framer.h"
#include "proto/packet.h"

#include <cstddef>
#include <iostream>
#include <optional>
#include <vector>

int main() {
//     main: id 7, text "hi"인 ChatPacket을 encode해서 프레임 전체를 출력한다
// 같은 프레임을 Framer에 넣고 꺼낸 FrameView의 payload를 출력한다
// encode나 next가 실패하면 이유를 출력하고 1을 돌려준다
    std::optional<std::vector<std::byte>> frame = encode(ChatPacket{PlayerId{7}, "hi"});
    if (!frame) {
        std::cout << "encode failed\n";
        return 1;
    }
    print_hex(std::cout, frame.value());

    Framer framer;
    framer.feed(*frame);
    std::optional<FrameView> view = framer.next();
    if (!view) {
        std::cout << "no frame\n";
        return 1;
    }
    print_hex(std::cout, view->payload);
}