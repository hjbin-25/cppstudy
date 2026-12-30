//
// Created by Hwang JeongBin on 12/30/26.
//

#include "proto/byte_reader.h"
#include "proto/packet.h"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <span>
#include <vector>

std::optional<std::size_t> payload_length_assert(std::span<const std::byte> header) {
    ByteReader reader(header);
    std::optional<std::size_t> length = reader.read<std::uint16_t>();
    if (!length)
        return std::nullopt;
    assert(*length <= kMaxPayload);
    return *length;
}

std::optional<std::size_t> payload_length_checked(std::span<const std::byte> header) {
    ByteReader reader(header);
    std::optional<std::size_t> length = reader.read<std::uint16_t>();
    if (!length || *length > kMaxPayload)
        return std::nullopt;
    return *length;
}

// main: 헤더 바이트 ff ff 00 01을 만들어 checked를 먼저, assert 버전을 나중에 부르고 각각 accepted나 rejected를 출력한다
int main() {
    const std::vector<std::byte> header = {std::byte{0xff}, std::byte{0xff}, std::byte{0x00}, std::byte{0x01}};
    std::optional<std::size_t> checked_v = payload_length_checked(header);
    std::optional<std::size_t> assert_v = payload_length_assert(header);

    std::cout << (checked_v ? "accpeted" : "rejected") << "\n";
    std::cout << (assert_v ? "accpeted" : "rejected") << "\n";
}