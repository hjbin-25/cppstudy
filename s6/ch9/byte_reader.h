//
// Created by Hwang JeongBin on 12/15/26.
//

#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>

// 소유: X
// 빌리는 것: 파라미터로 받은 데이터를 span으로 빌려씀
// 소멸: 유효성을 떠나서 ByteReader가 소멸시 필드가 전부 따라 소멸됨
// 돌려주는 참조·span: ByteReader가 쓰이는 동안 원본 데이터가 살아 있고 재할당되지 않아야 함
//      해당 자료의 변경 사항을 실시간으로 추적하지는 못함
// 실패: 읽으려 하는 byte 보다 남은 byte가 더 적을 경우 실패함
// 왜: 읽기용이기 때문에 span의 내부가 const로 구성됨, span으로 불필요한 복사·이동을 없앰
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

        std::uint8_t v = std::to_integer<std::uint8_t>(data_[pos_]);
        pos_ += 1;
        return v;
    }

    std::optional<std::uint16_t> read_u16() {
        if (remaining() < 2)
            return std::nullopt;

        std::uint16_t v = static_cast<std::uint16_t>((std::to_integer<std::uint16_t>(data_[pos_]) << 8)
            | std::to_integer<std::uint16_t>(data_[pos_ + 1]));
        pos_ += 2;
        return v;
    }

    std::optional<std::uint32_t> read_u32() {
        if (remaining() < 4)
            return std::nullopt;

        std::uint32_t v= (std::to_integer<std::uint32_t>(data_[pos_]) << 24)
            | (std::to_integer<std::uint32_t>(data_[pos_ + 1]) << 16)
            | (std::to_integer<std::uint32_t>(data_[pos_ + 2]) << 8)
            | std::to_integer<std::uint32_t>(data_[pos_ + 3]);
        pos_ += 4;
        return v;
    }

    std::optional<std::int16_t> read_i16() {
        if (remaining() < 2)
            return std::nullopt;

        std::int16_t v = static_cast<std::int16_t>((std::to_integer<std::int16_t>(data_[pos_]) << 8)
            | std::to_integer<std::int16_t>(data_[pos_ + 1]));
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