//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch7/byte_reader.h"
#include "ch8/chunks.h"
#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <span>
#include <vector>

void naive_handle(std::span<const std::byte> chunk) {
    ByteReader reader(chunk);
    std::optional<std::uint16_t> len = reader.read_u16();
    std::optional<std::uint16_t> type = reader.read_u16();
    if (!len || !type) {
        std::cout << "  short chunk [" << to_hex(chunk) << "] -> dropped\n";
        return;
    }
    std::cout << "  len=" << *len << " type=" << *type << " payload=[" << to_hex(chunk.subspan(4)) << "]\n";
}

int main() {
    std::vector<std::byte> stream = {
        std::byte{0x02}, std::byte{0x01}, std::byte{'h'}, std::byte{'i'},
        std::byte{0x03}, std::byte{0x02}, std::byte{'y'}, std::byte{'o'}, std::byte{'!'},
    };

    std::cout << "cast 1: one chunk per packet\n";
    for (std::span<const std::byte> c : split_sizes(stream, {6, 7})) naive_handle(c);

    std::cout << "case 2: both in one chunk\n";
    for (std::span<const std::byte> c : split_sizes(stream, {13})) naive_handle(c);

    std::cout << "case 3: cut in the middle\n";
    for (std::span<const std::byte> c : split_sizes(stream, {3, 5, 5})) naive_handle(c);
}