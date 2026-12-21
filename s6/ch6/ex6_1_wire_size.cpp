//
// Created by Hwang JeongBin on 12/21/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>

inline constexpr int kMaxPayload = 1024;
inline constexpr int kMaxChatText = 256;

constexpr std::size_t chat_payload_size(std::size_t text_len) {
    return sizeof(std::uint32_t) + sizeof(std::uint16_t) + text_len;
}

static_assert(chat_payload_size(0) == 6);
static_assert(chat_payload_size(kMaxChatText) <= kMaxPayload);

int main(int argc, char*[]) {
    std::cout << chat_payload_size(kMaxChatText) << " " << chat_payload_size(static_cast<std::size_t>(argc) * 10) << "\n";
}