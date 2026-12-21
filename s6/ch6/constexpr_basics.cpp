//
// Created by Hwang JeongBin on 12/21/26.
//

#include <array>
#include <cstddef>
#include <iostream>

constexpr std::size_t frame_size(std::size_t payload) {
    return 4 + payload;
}

int main(int argc, char*[]) {
    const int a = argc;
    // constexpr int b = argc;

    constexpr std::size_t move_frame = frame_size(8);
    static_assert(move_frame == 12);
    std::array<int, frame_size(8)> buf{};
    std::size_t n = frame_size(static_cast<std::size_t>(argc));

    std::cout << a << ' ' << move_frame << ' ' << buf.size() << ' ' << n << '\n';
}