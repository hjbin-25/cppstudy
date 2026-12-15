//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch8/chunks.h"
#include "ch9/framer.h"
#include "ch9/packet.h"
#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <vector>

int g_fail = 0;

void check(bool ok, const char* what) {
    if (!ok) {
        ++g_fail;
        std::cout << "  FAIL: " << what << "\n";
    }
}

void report(const char* name, int fail_before) {
    std::cout << (g_fail == fail_before ? "PASS " : "FAIL ") << name << "\n";
}

bool same_move(const MovePacket& a, const MovePacket& b) {
    return a.player_id == b.player_id && a.x == b.x && a.y == b.y;
}

// 조각들을 차례로 feed하고, feed마다 꺼낼 수 있는 프레임을 전부 decode해서 모은다.
// FrameView는 다음 feed 전에 decode로 값을 만들어 둔다 (FrameView를 모으지 않음).
struct Collected {
    std::vector<MovePacket> moves;
    std::vector<ChatPacket> chats;
    std::vector<std::uint16_t> unknown_types;
    int decode_fail = 0;
};

Collected run(Framer& framer, const std::vector<std::span<const std::byte>>& chunks) {
    Collected c;
    for (std::span<const std::byte> chunk : chunks) {
        framer.feed(chunk);
        while (std::optional<FrameView> f = framer.next()) {
            if (f->type == kTypeMove) {
                std::optional<MovePacket> m = decode_move(f->payload);
                if (m) c.moves.push_back(*m); else ++c.decode_fail;
            } else if (f->type == kTypeChat) {
                std::optional<ChatPacket> ch = decode_chat(f->payload);
                if (ch) c.chats.push_back(*ch); else ++c.decode_fail;
            } else {
                c.unknown_types.push_back(f->type);
            }
        }
    }
    return c;
}

std::vector<std::byte> concat(const std::vector<std::byte>& a, const std::vector<std::byte>& b) {
    std::vector<std::byte> out;
    out.reserve(a.size() + b.size());
    out.insert(out.end(), a.begin(), a.end());
    out.insert(out.end(), b.begin(), b.end());
    return out;
}

void test_encode_bytes() {
    int before = g_fail;
    std::vector<std::byte> f = encode(MovePacket{42, -1, 5});
    check(to_hex(f) == "00 08 00 01 00 00 00 2a ff ff 00 05", "move bytes (big endian)");

    std::optional<std::vector<std::byte>> c = encode(ChatPacket{7, "hi"});
    check(c.has_value(), "chat encodes");
    if (c) check(to_hex(*c) == "00 08 00 02 00 00 00 07 00 02 68 69", "chat bytes");
    report("encode_bytes", before);
}

void test_roundtrip() {
    int before = g_fail;
    std::vector<std::byte> f = encode(MovePacket{0xdeadbeef, -32768, 32767});
    std::span<const std::byte> payload = std::span<const std::byte>(f).subspan(kHeaderSize);
    std::optional<MovePacket> m = decode_move(payload);
    check(m.has_value() && same_move(*m, MovePacket{0xdeadbeef, -32768, 32767}), "move roundtrip");

    std::optional<std::vector<std::byte>> c = encode(ChatPacket{1, ""});
    check(c.has_value(), "empty chat encodes");
    if (c) {
        std::optional<ChatPacket> back = decode_chat(std::span<const std::byte>(*c).subspan(kHeaderSize));
        check(back.has_value() && back->player_id == 1 && back->text.empty(), "empty chat roundtrip");
    }
    report("roundtrip", before);
}

void test_decode_rejects() {
    int before = g_fail;
    std::vector<std::byte> f = encode(MovePacket{1, 2, 3});
    std::span<const std::byte> payload = std::span<const std::byte>(f).subspan(kHeaderSize);
    check(!decode_move(payload.first(7)).has_value(), "short move payload rejected");

    std::vector<std::byte> longer(payload.begin(), payload.end());
    longer.push_back(std::byte{0});
    check(!decode_move(longer).has_value(), "trailing byte rejected");

    // 채팅: 글자 수 필드는 5인데 실제 글자는 2바이트
    std::vector<std::byte> bad_chat = {std::byte{0}, std::byte{0}, std::byte{0}, std::byte{1},
                                       std::byte{0}, std::byte{5}, std::byte{'h'}, std::byte{'i'}};
    check(!decode_chat(bad_chat).has_value(), "chat with lying length rejected");

    std::optional<std::vector<std::byte>> too_long = encode(ChatPacket{1, std::string(kMaxChatText + 1, 'x')});
    check(!too_long.has_value(), "too long chat not encoded");
    report("decode_rejects", before);
}

void test_whole() {
    int before = g_fail;
    std::vector<std::byte> f = encode(MovePacket{42, -1, 5});
    Framer framer;
    Collected c = run(framer, split_every(f, 0));
    check(c.moves.size() == 1 && same_move(c.moves[0], MovePacket{42, -1, 5}), "one move");
    check(framer.buffered() == 0 && !framer.broken(), "nothing left");
    report("whole", before);
}

void test_one_byte_at_a_time() {
    int before = g_fail;
    std::optional<std::vector<std::byte>> chat = encode(ChatPacket{9, "hello"});
    check(chat.has_value(), "chat encodes");
    if (!chat) { report("one_byte_at_a_time", before); return; }
    std::vector<std::byte> stream = concat(*chat, encode(MovePacket{9, 10, -10}));
    Framer framer;
    Collected c = run(framer, split_every(stream, 1));
    check(c.chats.size() == 1 && c.chats[0].text == "hello", "chat after 1-byte feeds");
    check(c.moves.size() == 1 && same_move(c.moves[0], MovePacket{9, 10, -10}), "move after 1-byte feeds");
    check(framer.buffered() == 0, "nothing left");
    report("one_byte_at_a_time", before);
}

void test_two_in_one_feed() {
    int before = g_fail;
    std::vector<std::byte> stream = concat(encode(MovePacket{1, 1, 1}), encode(MovePacket{2, 2, 2}));
    Framer framer;
    framer.feed(stream);
    std::optional<FrameView> a = framer.next();
    std::optional<FrameView> b = framer.next();     // a는 아직 유효 (feed 전)
    std::optional<FrameView> none = framer.next();
    check(a.has_value() && b.has_value() && !none.has_value(), "two frames then none");
    if (a && b) {
        std::optional<MovePacket> ma = decode_move(a->payload);
        std::optional<MovePacket> mb = decode_move(b->payload);
        check(ma && mb && ma->player_id == 1 && mb->player_id == 2, "both decoded in order");
    }
    report("two_in_one_feed", before);
}

void test_cut_in_header() {
    int before = g_fail;
    std::vector<std::byte> stream = concat(encode(MovePacket{5, 0, 0}), encode(MovePacket{6, 0, 0}));
    // 첫 헤더 중간(2바이트) / 두 번째 헤더 중간(12+1바이트 지점) / 나머지
    Framer framer;
    Collected c = run(framer, split_sizes(stream, {2, 11, 3}));
    check(c.moves.size() == 2 && c.moves[0].player_id == 5 && c.moves[1].player_id == 6, "both moves");

    Framer f2;
    f2.feed(std::span<const std::byte>(stream).first(3));
    check(!f2.next().has_value() && f2.buffered() == 3 && !f2.broken(), "3 bytes: wait, not broken");
    report("cut_in_header", before);
}

void test_length_over_limit() {
    int before = g_fail;
    // 길이 필드 0xffff: 상한 1024를 넘음
    std::vector<std::byte> evil = {std::byte{0xff}, std::byte{0xff}, std::byte{0x00}, std::byte{0x01}};
    Framer framer;
    framer.feed(evil);
    check(!framer.next().has_value(), "no frame");
    check(framer.broken(), "broken");
    framer.feed(encode(MovePacket{1, 1, 1}));       // broken 뒤에는 무시
    check(!framer.next().has_value() && framer.buffered() == 0, "ignored after broken");

    // 상한을 정확히 채운 길이는 허용
    Framer ok_framer(4);
    std::vector<std::byte> four = {std::byte{0}, std::byte{4}, std::byte{0}, std::byte{99},
                                   std::byte{1}, std::byte{2}, std::byte{3}, std::byte{4}};
    ok_framer.feed(four);
    std::optional<FrameView> f = ok_framer.next();
    check(f.has_value() && f->payload.size() == 4 && !ok_framer.broken(), "length == max is ok");
    report("length_over_limit", before);
}

void test_unknown_type() {
    int before = g_fail;
    std::vector<std::byte> payload = {std::byte{1}, std::byte{2}};
    std::vector<std::byte> stream = concat(make_frame(99, payload), encode(MovePacket{3, 3, 3}));
    Framer framer;
    Collected c = run(framer, split_every(stream, 0));
    check(c.unknown_types.size() == 1 && c.unknown_types[0] == 99, "unknown type framed");
    check(!is_known_type(99) && is_known_type(kTypeMove), "is_known_type");
    check(c.moves.size() == 1, "next frame still read");
    report("unknown_type", before);
}

int main() {
    test_encode_bytes();
    test_roundtrip();
    test_decode_rejects();
    test_whole();
    test_one_byte_at_a_time();
    test_two_in_one_feed();
    test_cut_in_header();
    test_length_over_limit();
    test_unknown_type();
    std::cout << (g_fail == 0 ? "ALL PASS" : "SOME FAILED") << "\n";
    return g_fail == 0 ? 0 : 1;
}