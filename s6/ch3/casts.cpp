//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>

struct Base {
    virtual ~Base() {}
};

struct Conn : Base {
    int fd = 7;
};

struct Timer : Base {};

void print_name(char* s) {
    std::cout << s << "\n";
}

int main() {
    double d = 3.99;
    int i = static_cast<int>(d);
    std::uint16_t big = 0x1234;
    std::uint8_t low = static_cast<std::uint8_t>(big);
    std::cout << i << " " << static_cast<int>(low) << "\n";

    std::byte raw[2] = {std::byte{'h'}, std::byte{'i'}};
    const char *text = reinterpret_cast<const char*>(raw);
    std::cout << text[0] << text[1] << "\n";

    std::string name = "server";
    print_name(const_cast<char*>(name.c_str()));

    Conn c;
    Timer t;
    Base* p1 = &c;
    Base* p2 = &t;
    Conn* c1 = dynamic_cast<Conn*>(p1);
    Conn* c2 = dynamic_cast<Conn*>(p2);
    std::cout << (c1 != nullptr) << ' ' << (c2 != nullptr) << '\n';
}