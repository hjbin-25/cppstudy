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
#include <concepts>
#include <type_traits>

// std::vector<std::byte> buf_ 소유
// 빌리지 않음
// 소멸하면 buf_도 소멸
// bytes()는 take 전까지 유효, 이외에 재할당시 무효, 값이 바뀌는 걸 반영하지 못함
// write_string이 0xffff를 넘으면 false
// 빅엔디언으로 설계 및 template으로 여러 타입의 함수를 하나로 구성
class ByteWriter {
public:
    ByteWriter() = default;
    explicit ByteWriter(std::size_t expected_size) {
        buf_.reserve(expected_size);
    }

    template <std::integral T>
        requires (!std::is_same_v<T, bool>)
    void write(T v) {
        using U = std::make_unsigned_t<T>;
        U u = static_cast<U>(v);

        for (std::size_t i = sizeof(U); i > 0; --i)
            buf_.push_back(static_cast<std::byte>((u >> ((i - 1) * 8)) & 0xff));
    }

    void write_bytes(std::span<const std::byte> bytes) {
        buf_.insert(buf_.end(), bytes.begin(), bytes.end());
    }

    [[nodiscard]] bool write_string(std::string_view s) {
        if (s.size() > 0xffff)
            return false;

        write(static_cast<std::uint16_t>(s.size()));
        for (char c : s)
            buf_.push_back(static_cast<std::byte>(c));
        return true;
    }

    std::size_t size() const {
        return buf_.size();
    }

    // buf_가 재할당, 소멸전까지 유효, 값이 바뀌면 반영 안 됨
    // 불필요한 복사, 이동 없이 참조만으로 값을 보기 위해서
    // take() 이후 사용 금지: clear()가 메모리를 풀지 않아 이전 바이트를 조용히 읽음
    std::span<const std::byte> bytes() const {
        return buf_;
    }

    // 꺼내 가면 Writer 쪽 내용이 사라진다 (복사 후 삭제)
    [[nodiscard]] std::vector<std::byte> take() {
        std::vector<std::byte> target = buf_;
        buf_.clear();
        return target;
    }

private:
    std::vector<std::byte> buf_;
};