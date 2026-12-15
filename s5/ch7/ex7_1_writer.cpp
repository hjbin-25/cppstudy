//
// Created by Hwang JeongBin on 12/15/26.
//

#include "ch7/byte_writer.h"
#include "hexdump.h"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

// u8 0x7f, u16 0x1234, u32 0xdeadbeef, i16 -2를 쓴 뒤 to_hex(w.bytes()).
// 이어서 "hi", 70000바이트 문자열을 write_string하고 결과와 size를 찍는다. 마지막에 take() 결과 크기와 Writer 크기
int main() {
    ByteWriter w(16);
    std::cout << "size = " << w.size() << "\n";

    w.write_u8(0x7f);
    w.write_u16(0x1234);
    w.write_u32(0xdeadbeef);
    w.write_i16(-2);

    std::cout << "to_hex: " << to_hex(w.bytes()) << "\n";

    bool ok = w.write_string("hi");
    std::cout << "ok: " << ok << "\n";
    std::cout << "size = " << w.size() << "\n";
    std::cout << "to_hex: " << to_hex(w.bytes()) << "\n";

    std::string s(70000, 'x');
    bool wrong = w.write_string(s);
    std::cout << "wrong: " << wrong << "\n";
    std::cout << "size = " << w.size() << "\n";

    std::vector<std::byte> out = w.take();
    std::cout << "out.size() = " << out.size() << "\n";
    std::cout << "taken.size() = " << w.size() << "\n";
}