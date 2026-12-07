//
// Created by Hwang JeongBin on 12/7/26.
//

#include <iostream>
#include <string>
#include <string_view>

std::string make_name() {
    return "a name long enough to live on the heap";
}

int main() {
    std::string_view name = make_name();
    std::cout << name << "\n";
}