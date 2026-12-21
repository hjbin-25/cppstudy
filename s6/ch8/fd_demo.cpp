//
// Created by Hwang JeongBin on 12/22/26.
//

#include "ch8/fd_traits.h"
#include "ch8/unique_handle.h"

#include <iostream>
#include <unistd.h>

using Fd = UniqueHandle<FdTraits>;

int main() {
    int fds[2];
    if (::pipe(fds) != 0) {
        std::cout << "pipe failed\n";
        return 1;
    }
    Fd rd(fds[0]);
    Fd wr(fds[1]);

    ssize_t w = ::write(wr.get(), "hi", 2);
    char buf[2];
    ssize_t r = ::read(rd.get(), buf, 2);
    std::cout << w << ' ' << r << ' ' << buf[0] << buf[1] << '\n';
}