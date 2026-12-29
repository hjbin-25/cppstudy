//
// Created by Hwang JeongBin on 12/15/26.
//

#pragma once

#include "proto/byte_reader.h"
#include "proto/packet.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <optional>
#include <vector>

// 소유: X
// 빌리는 것: Framer가 준 frame 하나를 빌려 쓰고 있음
// 소멸: 유효성을 떠나서 FrameView가 소멸시 필드가 전부 따라 소멸됨
// 돌려주는 참조·span: 필드 payload가 span, 참조하던 데이터가 소멸, 재할당 시 무효, feed 내부의 erase로 당겨질 때도 무효
//      이 Framer에 다음 feed()를 부르기 전까지 유효, next()를 여러 번 불러도 앞서 꺼낸 것은 유효
// 실패: X, 로직이 없음
// 왜: 읽기용이기 때문에 span의 내부가 const로 구성됨, span으로 불필요한 복사·이동을 없앰
struct FrameView {
    std::uint16_t type;
    std::span<const std::byte> payload;
};

// 소유: buf_ 소유
// 빌리는 것: X
// 소멸: Framer가 소멸하면 buf_도 소멸, FrameView도 무효
// 돌려주는 참조·span: FrameView의 span이 참조하는 vector를 가지고 있음, FrameView보다 먼저 소멸되면 안됨
// 실패: max_payload 보다 헤더의 길이 정보가 더 클 경우, feed는 무시 next는 항상 실패 호출한 쪽에서 연결을 끊어야함
// 왜: 연속된 메모리에 저장되어 있어야지 span에 빌려줄 수 있음, vector는 동적배열 구조, deque는 블록이 나뉘어져 연속 구조가 아님
class Framer {
public:
    explicit Framer(std::size_t max_payload = kMaxPayload) : max_payload_(max_payload) {}
    Framer(const Framer&) = delete;
    Framer& operator=(const Framer&) = delete;

    void feed(std::span<const std::byte> bytes) {
        if (broken_)
            return;
        buf_.erase(buf_.begin(), buf_.begin() + static_cast<std::ptrdiff_t>(read_pos_));
        read_pos_ = 0;
        buf_.insert(buf_.end(), bytes.begin(), bytes.end());
    }

    // feed 후 next()가 nullopt가 될 때까지 꺼낸다
    // nullopt 이후 broken() 확인하기
    [[nodiscard]] std::optional<FrameView> next() {
        if (broken_)
            return std::nullopt;

        std::span<const std::byte> remain = std::span<const std::byte>(buf_).subspan(read_pos_);

        ByteReader header(remain);
        std::optional<std::uint16_t> len = header.read<std::uint16_t>();
        std::optional<std::uint16_t> type = header.read<std::uint16_t>();
        if (!len || !type)
            return std::nullopt;
        if (*len > max_payload_) {
            broken_ = true;
            buf_.clear();
            read_pos_ = 0;
            return std::nullopt;
        }
        if (remain.size() < kHeaderSize + *len)
            return std::nullopt;

        FrameView view{*type, remain.subspan(kHeaderSize, *len)};
        read_pos_ += kHeaderSize + *len;
        return view;
    }

    bool broken() const {
        return broken_;
    }

    std::size_t buffered() const {
        return buf_.size() - read_pos_;
    }

private:
    std::vector<std::byte> buf_;
    std::size_t read_pos_ = 0;
    std::size_t max_payload_;
    bool broken_ = false;
};