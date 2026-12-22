//
// Created by Hwang JeongBin on 12/22/26.
//

#include "ch9/byte_writer.h"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>

template <typename T>
void write_loose(ByteWriter& w, T value) {
    const std::uint64_t u = static_cast<std::uint64_t>(value);
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        const std::size_t shift = (sizeof(T) - 1 + i) * 8;
        w.write(static_cast<std::uint8_t>((u >> shift) & 0xffu));
    }
}

void dump(const ByteWriter& w) {
    for (std::byte b : w.bytes())
        std::cout << std::hex << std::setw(2) << std::setfill('0') << std::to_integer<int>(b) << ' ';
    std::cout << std::dec << "\n";
}

int main() {
    ByteWriter w;
    write_loose(w, 3.7f);
    // w.write(3.7f);
    dump(w);

    std::cout << std::hex << std::bit_cast<std::uint32_t>(3.7f) << std::dec << '\n';
}