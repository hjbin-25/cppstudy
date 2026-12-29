//
// Created by Hwang JeongBin on 12/28/26.
//

#include "scope.h"

#include <iostream>

void print_library_side() {
    std::cout << "scope.cpp:";
#ifdef DEF_PRIVATE
    std::cout << " PRIVATE";
#endif
#ifdef DEF_PUBLIC
    std::cout << " PUBLIC";
#endif
#ifdef DEF_INTERFACE
    std::cout << " INTERFACE";
#endif
    std::cout << "\n";
}