//
// Created by Hwang JeongBin on 12/21/26.
//

#pragma once

#include <cstdint>

template <typename Tag>
class StrongId {
public:
    constexpr explicit StrongId(std::uint32_t v) noexcept : value_(v) {}

    constexpr std::uint32_t value() const noexcept { return value_; }

    bool operator==(const StrongId&) const = default;

private:
    std::uint32_t value_;
};