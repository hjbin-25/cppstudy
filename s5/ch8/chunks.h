//
// Created by Hwang JeongBin on 12/15/26.
//

#pragma once

#include <algorithm>
#include <cstddef>
#include <span>
#include <vector>

// 파라미터로 들어온 span이 참조하는 값이 사라지거나 재할당 되기 전까지
inline std::vector<std::span<const std::byte>> split_every(std::span<const std::byte> all, std::size_t n) {
    std::vector<std::span<const std::byte>> out;

    if (n == 0) {
        out.push_back(all);
        return out;
    }

    for (std::size_t pos = 0; pos < all.size(); pos += n) {
        std::size_t len = std::min(n, all.size() - pos);
        out.push_back(all.subspan(pos, len));
    }
    return out;
}

// 파라미터로 들어온 span이 참조하는 값이 사라지거나 재할당 되기 전까지
inline std::vector<std::span<const std::byte>> split_sizes(
    std::span<const std::byte> all, const std::vector<std::size_t>& sizes
) {
    std::vector<std::span<const std::byte>> out;

    std::size_t pos = 0;
    for (std::size_t want : sizes) {
        if (pos == all.size())
            break;
        std::size_t len = std::min(want, all.size() - pos);
        if (len == 0)
            continue;
        out.push_back(all.subspan(pos, len));
        pos += len;
    }

    if (pos < all.size())
        out.push_back(all.subspan(pos));

    return out;
}