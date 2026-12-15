//
// Created by Hwang JeongBin on 12/15/26.
//

#pragma once

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <span>
#include <string>

// data_가 가리키는 버퍼는 data_가 사라지기 전까지는 모조건 살아있어야함
// data_는 ByteWriter의 std::vector<std::byte>를 빌리는 걸로 보임
class ByteReader {
public:
    explicit ByteReader(std::span<const std::byte> data) : data_(data) {}

    std::size_t position() const {
        return pos_;
    }

    std::size_t remaining() const {
        return data_.size() - pos_;
    }

    std::optional<std::uint8_t> read_u8() {
        if (remaining() < 1)
            return std::nullopt;

        auto v = std::to_integer<std::uint8_t>(data_[pos_]);
        pos_ += 1;
        return v;
    }

    std::optional<std::uint16_t> read_u16() {
        if (remaining() < 2)
            return std::nullopt;

        auto v = (std::to_integer<std::uint16_t>(data_[pos_]) << 8)
            | std::to_integer<std::uint16_t>(data_[pos_ + 1]);
        pos_ += 2;
        return v;
    }

    std::optional<std::uint32_t> read_u32() {
        if (remaining() < 4)
            return std::nullopt;

        auto v= (std::to_integer<std::uint32_t>(data_[pos_]) << 24)
            | (std::to_integer<std::uint32_t>(data_[pos_ + 1]) << 16)
            | (std::to_integer<std::uint32_t>(data_[pos_ + 2]) << 8)
            | std::to_integer<std::uint32_t>(data_[pos_ + 3]);
        pos_ += 4;
        return v;
    }

    std::optional<std::int16_t> read_i16() {
        if (remaining() < 2)
            return std::nullopt;

        auto v = (std::to_integer<std::int16_t>(data_[pos_]) << 8)
            | (std::to_integer<std::int16_t>(data_[pos_ + 1]));
        pos_ += 2;
        return v;
    }

    std::optional<std::string> read_string() {
        std::size_t start = pos_;
        std::optional<std::uint16_t> len = read_u16();
        if (!len.has_value())
            return std::nullopt;
        if (remaining() < *len) {
            pos_ = start;
            return std::nullopt;
        }
        std::string s = std::string(reinterpret_cast<const char*>(data_.data() + pos_), *len);
        pos_ += *len;
        return s;
    }

private:
    std::span<const std::byte> data_;
    std::size_t pos_ = 0;
};