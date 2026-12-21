//
// Created by Hwang JeongBin on 12/21/26.
//

#include "ch8/unique_handle.h"

#include <iostream>
#include <utility>

struct LogTraits {
    using handle_type = int;
    static constexpr int invalid() noexcept { return -1; }
    static void close(int h) noexcept { std::cout << "close " << h << '\n'; }
};

using LogHandle = UniqueHandle<LogTraits>;

int main() {
    LogHandle a{3};
    {
        LogHandle b{4};
        std::cout << "inner end\n";
    }
    LogHandle c = std::move(a);
    std::cout << (a ? "a valid" : "a empty") << '\n';
    c.reset(5);
    std::cout << "main end\n";
}

// inner end
// close 4
// a empty
// close 3
// main end
// close 5