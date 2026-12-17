//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

struct Header {
    std::uint16_t len;
    std::uint16_t type;
};

static_assert(sizeof(Header) == 4);
static_assert(alignof(Header) == 2);

int main(int argc, char*[]) {
    constexpr std::size_t two_headers = sizeof(Header) * 2;
    std::vector<int> v(static_cast<std::size_t>(argc));
    std::cout << two_headers << ' ' << v.size() << ' ' << alignof(Header) << '\n';
}