//
// Created by Hwang JeongBin on 12/14/26.
//

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>

bool length_field(const std::string& text, std::uint16_t& out) {
    if (std::in_range<std::uint16_t>(text.size())) {
        out = static_cast<std::uint16_t>(text.size());
        return true;
    }
    return false;
}

int main() {
    std::string short_text = "hello";
    std::string long_text(70000, 'x');

    std::uint16_t len = 0;
    bool ok = length_field(short_text, len);
    std::cout << "short: ok=" << ok << " len=" << len << "\n";

    len = 0;
    ok = length_field(long_text, len);
    std::cout << "long: ok=" << ok << " len=" << len << "\n";

    std::uint16_t silent = static_cast<std::uint16_t>(long_text.size());
    std::cout << "silent cast = " << silent << "\n";
}