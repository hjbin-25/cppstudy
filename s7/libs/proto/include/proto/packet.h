//
// Created by Hwang JeongBin on 12/15/26.
//

#pragma once

#include "proto/byte_reader.h"
#include "proto/byte_writer.h"
#include "proto/strong_id.h"

#include <cstddef>
#include <cstdint>
#include <cassert>
#include <span>
#include <vector>
#include <utility>
#include <string>
#include <optional>

inline constexpr std::size_t kHeaderSize = 4;
inline constexpr std::size_t kMaxPayload = 1024;
inline constexpr std::size_t kMaxChatText = 256;

inline constexpr std::uint16_t kTypeMove = 1;
inline constexpr std::uint16_t kTypeChat = 2;

struct PlayerTag;
using PlayerId = StrongId<PlayerTag>;

struct MovePacket {
    PlayerId player_id;
    std::int16_t x;
    std::int16_t y;
};

struct ChatPacket {
    PlayerId player_id;
    std::string text;
};

inline constexpr std::size_t kMovePayloadSize =
    sizeof(MovePacket::player_id) + sizeof(MovePacket::x) + sizeof(MovePacket::y);

static_assert(kHeaderSize == sizeof(std::uint16_t) * 2);
static_assert(kMovePayloadSize == 8);
static_assert(sizeof(PlayerId) == sizeof(std::uint32_t));
static_assert(kMaxPayload <= 0xffff, "길이 필드가 u16");
static_assert(sizeof(std::uint32_t) + sizeof(std::uint16_t) + kMaxChatText <= kMaxPayload);

inline bool is_known_type(std::uint16_t type) {
    return type == kTypeMove || type == kTypeChat;
}

// 돌려준 vector는 부르는 쪽이 소유
// payload.size() <= kMaxPayload. 부르는 쪽이 보장하고, 디버그 빌드에서 assert로 확인
[[nodiscard]] inline std::vector<std::byte> make_frame(std::uint16_t type, std::span<const std::byte> payload) {
    assert(payload.size() <= kMaxPayload);
    ByteWriter writer(kHeaderSize + payload.size());
    writer.write(static_cast<std::uint16_t>(payload.size()));   // header
    writer.write(type);                                         // type
    writer.write_bytes(payload);                                    // payload
    return writer.take();
}

[[nodiscard]] inline std::vector<std::byte> encode(const MovePacket& mp) {
    ByteWriter body(kMovePayloadSize);    // payload가 4 + 2 + 2
    body.write(mp.player_id.value());
    body.write(mp.x);
    body.write(mp.y);
    return make_frame(kTypeMove, body.bytes());     // body가 살아있는 동안 make_frame에게 넘기고 이를 복사함
}

[[nodiscard]] inline std::optional<std::vector<std::byte>> encode(const ChatPacket& cp) {
    if (cp.text.size() > kMaxChatText)
        return std::nullopt;

    ByteWriter body(sizeof(std::uint32_t) + sizeof(std::uint16_t) + cp.text.size());     // player_id(4 bytes), write_string 내부에 문자열 길이(2 bytes)
    body.write(cp.player_id.value());
    if (!body.write_string(cp.text))
        return std::nullopt;
    return make_frame(kTypeChat, body.bytes());     // body가 살아있는 동안 make_frame에게 넘기고 이를 복사함
}

// 소유: X
// 빌리는 것: 파라미터로 받은 span으로 참조하는 데이터를 빌림
// 소멸: 함수가 끝나면 파라미터로 받은 span도 소멸
// 돌려주는 참조·span: X, optional로 감싸진 객체를 반환
// 실패: 필드 하나라도 조회에 실패하거나 잔여 byte가 있을 경우
// 왜: 실패하더라도 예외를 던지지 않고 조용히 실패를 알 수 있도록 optional로 감쌈
[[nodiscard]] inline std::optional<MovePacket> decode_move(std::span<const std::byte> payload) {
    ByteReader reader(payload);
    std::optional<std::uint32_t> player_id = reader.read<std::uint32_t>();
    std::optional<std::int16_t> x = reader.read<std::int16_t>();
    std::optional<std::int16_t> y = reader.read<std::int16_t>();
    if (!player_id || !x || !y || reader.remaining() != 0)
        return std::nullopt;
    return MovePacket{PlayerId{*player_id}, *x, *y};
}

[[nodiscard]] inline std::optional<ChatPacket> decode_chat(std::span<const std::byte> payload) {
    ByteReader reader(payload);
    std::optional<std::uint32_t> player_id = reader.read<std::uint32_t>();
    std::optional<std::string> text = reader.read_string();
    if (!player_id || !text || reader.remaining() != 0 || text->size() > kMaxChatText)
        return std::nullopt;
    return ChatPacket{PlayerId{*player_id}, std::move(*text)};
}