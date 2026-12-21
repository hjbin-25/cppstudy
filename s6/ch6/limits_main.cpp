//
// Created by Hwang JeongBin on 12/21/26.
//

#include "ch6/limits.h"

#include <iostream>

int main() {
    std::cout << std::boolalpha;
    std::cout << "old 같은 객체: " << (&kOldMax == old_max_addr_in_other()) << '\n';
    std::cout << "new 같은 객체: " << (&kNewMax == new_max_addr_in_other()) << '\n';
}