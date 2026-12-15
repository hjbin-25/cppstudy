//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch7/byte_reader.h"
#include "ch7/byte_writer.h"
#include "hexdump.h"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

// 다 읽은 뒤 read_u8이 실패하는지, 길이 필드가 10인데 내용이 2바이트인 문자열이 실패하고 위치가 0으로 남는지 찍는다
int main() {
    ByteWriter w;
    w.write_u16(0xbeef);
    w.write_i16(-300);
    w.write_string("abc");

    std::vector<std::byte> out = w.take();

    ByteReader reader(out);
    std::optional<std::uint16_t> a = reader.read_u16();
    std::optional<std::int16_t> b = reader.read_i16();
    std::optional<std::string> c = reader.read_string();

    std::cout << hex16(a.value_or(0)) << " " << b.value_or(0) << " " << c.value_or("") << "\n";

    std::optional<std::uint8_t> d = reader.read_u8();
    if (!d)
        std::cout << "실패\n";

    std::vector<std::byte> broken = {std::byte{0x00}, std::byte{0x0a}, std::byte{'h'}, std::byte{'i'}};
    ByteReader reader2(broken);
    std::optional<std::string> t = reader2.read_string();
    std::cout << "broken string: " << t.value_or("실패") << " pos=" << reader2.position() << "\n";
}