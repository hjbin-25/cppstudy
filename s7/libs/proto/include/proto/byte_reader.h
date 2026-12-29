//
// Created by Hwang JeongBin on 12/15/26.
//

#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <concepts>
#include <type_traits>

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

    template <std::integral T>
        requires (!std::is_same_v<T, bool>)
    [[nodiscard]] std::optional<T> read() {
        constexpr std::size_t n = sizeof(T);

        if (remaining() < n)
            return std::nullopt;

        using U = std::make_unsigned_t<T>;
        U u = 0;

        for (std::size_t i = 0; i < n; ++i)
            u = static_cast<U>((u << 8) | std::to_integer<U>(data_[pos_ + i]));

        pos_ += n;
        return static_cast<T>(u);
    }

    [[nodiscard]] std::optional<std::string> read_string() {
        std::size_t start = pos_;
        std::optional<std::uint16_t> len = read<std::uint16_t>();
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