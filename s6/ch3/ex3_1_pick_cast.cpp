//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

struct Base {
    virtual ~Base() {}
    int fd = 0;
};

struct Conn : Base {
    int fd = 9;
};

void legacy_log(char* msg) {}

int main() {
    std::size_t len = 300;
    std::uint16_t wire_len = 0;
    if (len <= 0xffff)
        wire_len = static_cast<std::uint16_t>(len);

    std::byte raw[3] = {std::byte{'a'}, std::byte{'b'}, std::byte{'c'}};
    std::string s(reinterpret_cast<const char*>(raw), 3);

    std::uint8_t level = 7;

    Conn c;
    Base* b = &c;
    Conn* conn = dynamic_cast<Conn*>(b);

    legacy_log(const_cast<char*>(s.c_str()));

    std::cout << wire_len << " " << s << " " << static_cast<int>(level) << " " << conn->fd << "\n";
}