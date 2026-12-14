//
// Created by Hwang JeongBin on 12/14/26.
//

#include <iostream>
#include <type_traits>

int main() {
    std::cout << "char is signed: " << std::is_signed_v<char> << "\n";

    char c = static_cast<char>(0xff);
    int i = c;
    std::cout << "char 0xff as int: " << i << "\n";

    signed char sc = static_cast<signed char>(0xff);
    unsigned char uc = 0xff;
    std::cout << "signed char: " << int{sc} << ", unsigned char: " << int{uc} << "\n";
}