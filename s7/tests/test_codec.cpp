//
// Created by Hwang JeongBin on 12/22/26.
//

#include "proto/byte_reader.h"
#include "proto/byte_writer.h"
#include "proto/framer.h"
#include "proto/packet.h"

#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <vector>

// 컴파일 시간 검사: 틀리면 빌드가 안 됨
static_assert(kHeaderSize == 4);
static_assert(kMovePayloadSize == 8);
static_assert(sizeof(PlayerId) == 4);

namespace {

int g_fail = 0;

void check(bool ok, const char* name) {
    if (!ok) {
        ++g_fail;
        std::cout << "FAIL: " << name << '\n';
    }
}

std::vector<std::byte> bytes_of(std::initializer_list<int> values) {
    std::vector<std::byte> out;
    for (int v : values)
        out.push_back(static_cast<std::byte>(v));
    return out;
}

bool same(std::span<const std::byte> a, std::span<const std::byte> b) {
    if (a.size() != b.size())
        return false;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (a[i] != b[i])
            return false;
    return true;
}

void test_write_read_ints() {
    ByteWriter w;
    w.write(std::uint8_t{0xAB});
    w.write(std::uint16_t{0x1234});
    w.write(std::uint32_t{0x01020304});
    w.write(std::int16_t{-2});
    w.write(std::int32_t{-1});
    w.write(std::uint64_t{0x0102030405060708});
    std::vector<std::byte> expected = bytes_of({
        0xAB,
        0x12, 0x34,
        0x01, 0x02, 0x03, 0x04,
        0xFF, 0xFE,
        0xFF, 0xFF, 0xFF, 0xFF,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08});
    check(same(w.bytes(), expected), "write: 크기별 빅 엔디언");

    ByteReader r(w.bytes());
    check(r.read<std::uint8_t>() == std::uint8_t{0xAB}, "read u8");
    check(r.read<std::uint16_t>() == std::uint16_t{0x1234}, "read u16");
    check(r.read<std::uint32_t>() == std::uint32_t{0x01020304}, "read u32");
    check(r.read<std::int16_t>() == std::int16_t{-2}, "read i16 음수");
    check(r.read<std::int32_t>() == std::int32_t{-1}, "read i32 음수");
    check(r.read<std::uint64_t>() == std::uint64_t{0x0102030405060708}, "read u64");
    check(r.remaining() == 0, "다 읽음");
}

void test_read_short() {
    std::vector<std::byte> data = bytes_of({0x01, 0x02, 0x03});
    ByteReader r(data);
    check(!r.read<std::uint32_t>().has_value(), "3바이트에서 u32 실패");
    check(r.position() == 0, "실패하면 위치 그대로");
    check(r.read<std::uint16_t>() == std::uint16_t{0x0102}, "그다음 u16은 성공");
    check(!r.read<std::uint16_t>().has_value(), "1바이트 남았을 때 u16 실패");
    check(r.read<std::uint8_t>() == std::uint8_t{0x03}, "마지막 u8");
}

void test_string() {
    ByteWriter w;
    check(w.write_string("hi"), "write_string 성공");
    check(same(w.bytes(), bytes_of({0x00, 0x02, 'h', 'i'})), "문자열 바이트");

    ByteWriter big;
    std::string too_long(0x10000, 'x');
    check(!big.write_string(too_long), "0xffff 초과 실패");
    check(big.size() == 0, "실패하면 아무것도 안 씀");

    std::string max_len(0xffff, 'y');
    check(big.write_string(max_len), "0xffff는 성공");

    std::vector<std::byte> cut = bytes_of({0x00, 0x05, 'a', 'b'});
    ByteReader r(cut);
    check(!r.read_string().has_value(), "내용이 모자라면 실패");
    check(r.position() == 0, "read_string 실패 시 위치 되돌림");
}

void test_take() {
    ByteWriter w(8);
    w.write(std::uint16_t{7});
    std::vector<std::byte> out = w.take();
    check(out.size() == 2, "take 결과 크기");
    check(w.size() == 0, "take 뒤 Writer는 비어 있음");
}

void test_move_encode_decode() {
    MovePacket mp{PlayerId{0x01020304}, 10, -5};
    std::vector<std::byte> frame = encode(mp);
    std::vector<std::byte> expected = bytes_of({
        0x00, 0x08, 0x00, 0x01,
        0x01, 0x02, 0x03, 0x04, 0x00, 0x0A, 0xFF, 0xFB});
    check(same(frame, expected), "Move 프레임 바이트");

    std::span<const std::byte> payload = std::span<const std::byte>(frame).subspan(kHeaderSize);
    std::optional<MovePacket> d = decode_move(payload);
    check(d.has_value(), "Move 디코드 성공");
    if (d) {
        check(d->player_id == PlayerId{0x01020304}, "Move id");
        check(d->x == 10 && d->y == -5, "Move x, y");
    }

    check(!decode_move(payload.first(7)).has_value(), "Move 7바이트 실패");
    std::vector<std::byte> longer(payload.begin(), payload.end());
    longer.push_back(std::byte{0});
    check(!decode_move(longer).has_value(), "Move 남는 바이트 실패");
}

void test_chat_encode_decode() {
    ChatPacket cp{PlayerId{7}, "hi"};
    std::optional<std::vector<std::byte>> frame = encode(cp);
    check(frame.has_value(), "Chat 인코드 성공");
    if (!frame)
        return;
    std::vector<std::byte> expected = bytes_of({
        0x00, 0x08, 0x00, 0x02,
        0x00, 0x00, 0x00, 0x07, 0x00, 0x02, 'h', 'i'});
    check(same(*frame, expected), "Chat 프레임 바이트");

    std::optional<ChatPacket> d = decode_chat(std::span<const std::byte>(*frame).subspan(kHeaderSize));
    check(d.has_value() && d->player_id == PlayerId{7} && d->text == "hi", "Chat 디코드");

    ChatPacket at_max{PlayerId{1}, std::string(kMaxChatText, 'a')};
    check(encode(at_max).has_value(), "Chat 256자 성공");
    ChatPacket over{PlayerId{1}, std::string(kMaxChatText + 1, 'a')};
    check(!encode(over).has_value(), "Chat 257자 실패");

    // 디코드 쪽 상한: 257자짜리 페이로드를 직접 만들어 넣음
    ByteWriter body;
    body.write(std::uint32_t{1});
    check(body.write_string(std::string(kMaxChatText + 1, 'b')), "257자 페이로드 만들기");
    check(!decode_chat(body.bytes()).has_value(), "Chat 디코드 257자 실패");
}

void test_framer() {
    std::vector<std::byte> a = encode(MovePacket{PlayerId{1}, 1, 2});
    std::optional<std::vector<std::byte>> b = encode(ChatPacket{PlayerId{2}, "yo"});
    check(b.has_value(), "framer용 Chat 인코드");
    if (!b)
        return;

    // 한 번에 두 프레임
    Framer f;
    std::vector<std::byte> both = a;
    both.insert(both.end(), b->begin(), b->end());
    f.feed(both);
    std::optional<FrameView> v1 = f.next();
    check(v1 && v1->type == kTypeMove && decode_move(v1->payload).has_value(), "첫 프레임 Move");
    std::optional<FrameView> v2 = f.next();
    check(v2 && v2->type == kTypeChat && decode_chat(v2->payload).has_value(), "둘째 프레임 Chat");
    check(!f.next().has_value(), "더 없음");
    check(f.buffered() == 0, "버퍼 비어 있음");

    // 1바이트씩
    Framer g;
    int frames = 0;
    for (std::byte x : both) {
        g.feed(std::span<const std::byte>(&x, 1));
        while (std::optional<FrameView> v = g.next())
            ++frames;
    }
    check(frames == 2, "1바이트씩 넣어도 프레임 2개");
    check(!g.broken(), "정상 입력은 broken 아님");

    // 길이 상한 초과
    Framer h(16);
    h.feed(bytes_of({0x00, 0x11, 0x00, 0x01}));   // 길이 17 > 16
    check(!h.next().has_value() && h.broken(), "상한 초과 → broken");
    h.feed(a);
    check(!h.next().has_value(), "broken 뒤 feed 무시");

    // 상한과 같으면 정상
    Framer k(8);
    k.feed(a);   // 페이로드 8
    check(k.next().has_value() && !k.broken(), "길이 == 상한은 정상");
}

void test_known_type() {
    check(is_known_type(kTypeMove) && is_known_type(kTypeChat), "아는 타입");
    check(!is_known_type(0) && !is_known_type(3), "모르는 타입");
}

}  // namespace

int main() {
    test_write_read_ints();
    test_read_short();
    test_string();
    test_take();
    test_move_encode_decode();
    test_chat_encode_decode();
    test_framer();
    test_known_type();

    if (g_fail == 0)
        std::cout << "ALL PASS\n";
    else
        std::cout << g_fail << " FAIL\n";
    return g_fail == 0 ? 0 : 1;
}