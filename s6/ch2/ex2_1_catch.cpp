//
// Created by Hwang JeongBin on 12/17/26.
//

#include <cassert>
#include <cstdint>
#include <limits>
#include <vector>

int main(int argc, char*[]) {
    std::vector<int> v(3);

    // int unsued = 3;     // 컴파일 경고 쓰지않는 변수
    // static_assert(sizeof(std::uint32_t) == 2, "u32가 2바이트?");  // 컴파일러 에러 static assert 4 == 2
    // v[3] = 1;       // ASan이 멈춤
    // assert(v.size() == 4);      // assert가 멈춤
    // int big = std::numeric_limits<int>::max(); big += argc;     // UBSan 안 멈춤, integer overflow
}