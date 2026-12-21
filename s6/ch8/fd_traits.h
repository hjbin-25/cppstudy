//
// Created by Hwang JeongBin on 12/22/26.
//

#pragma once

#include <unistd.h>

struct FdTraits {
    using handle_type = int;
    static constexpr int invalid() noexcept { return -1; }
    static void close(int fd) noexcept { ::close(fd); }
};