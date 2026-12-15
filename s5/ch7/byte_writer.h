//
// Created by Hwang JeongBin on 12/15/26.
//

#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>
#include <utility>

// 주석클래스 위에 소유 / 빌리는 것 / 소멸 / 돌려주는 span의 유효 기간 / 왜 이 타입을 적는다 (9.3 단계 1의 형식)
// std::vector<std::type> buf_ 소유
// 빌리지 않음
// 소멸하면 buf_도 소멸
// bytes()는 take 전까지 유효, 이외에 재할당시 무효, 값이 바뀌는 걸 반영하지 못함
// 빅엔디언으로 설계
class ByteWriter {
public:
    ByteWriter() = default;
    explicit ByteWriter(std::size_t expected_size) {
        buf_.reserve(expected_size);
    }

    void write_u8(std::uint8_t u) {
        buf_.push_back(static_cast<std::byte>(u));
    }

    void write_u16(std::uint16_t u) {
        buf_.push_back(static_cast<std::byte>((u >> 8) & 0xff));
        buf_.push_back(static_cast<std::byte>(u));
    }

    void write_u32(std::uint32_t u) {
        buf_.push_back(static_cast<std::byte>((u >> 24) & 0xff));
        buf_.push_back(static_cast<std::byte>((u >> 16) & 0xff));
        buf_.push_back(static_cast<std::byte>((u >> 8) & 0xff));
        buf_.push_back(static_cast<std::byte>(u));
    }

    void write_i16(std::int16_t i) {
        write_u16(static_cast<std::uint16_t>(i));
    }

    void write_bytes(std::span<const std::byte> bytes) {
        buf_.insert(buf_.end(), bytes.begin(), bytes.end());
    }

    bool write_string(std::string_view s) {
        if (s.size() > 0xffff)
            return false;

        write_u16(static_cast<std::uint16_t>(s.size()));
        for (char c : s)
            buf_.push_back(static_cast<std::byte>(c));
        return true;
    }

    std::size_t size() const {
        return buf_.size();
    }

    // buf_가 재할당, 소멸전까지 유효, 값이 바뀌면 반영 안 됨
    // 불필요한 복사, 이동 없이 참조만으로 값을 보기 위해서
    std::span<const std::byte> bytes() const {
        return buf_;
    }

    // 이동
    std::vector<std::byte> take() {
        std::vector<std::byte> target = buf_;
        buf_.clear();
        return target;
    }

private:
    std::vector<std::byte> buf_;
};