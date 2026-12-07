//
// Created by Hwang JeongBin on 12/7/26.
//

#include "server_v2_count.h"
#include <cstddef>
#include <iostream>
#include <memory>

int main() {
    // 3명 accept + join → size → bob을 disconnect → size → broadcast → size
    v2::Server server;
    v2::ChatRoom room;
    std::weak_ptr<Connection> a = server.accept("/dev/null", "alice");
    std::weak_ptr<Connection> b = server.accept("/dev/null", "bob");
    std::weak_ptr<Connection> c = server.accept("/dev/null", "carol");

    room.join(a);
    room.join(b);
    room.join(c);

    std::cout << "size=" << room.size() << "\n";

    std::shared_ptr<Connection> bob = b.lock();
    int fd = bob->fd();
    bob.reset();
    server.disconnect(fd);

    std::cout << "size=" << room.size() << "\n";

    std::size_t sent = room.broadcast("hi");
    std::cout << "sent=" << sent << "\n";
    std::cout << "size=" << room.size() << "\n";
}

// size=3
// disconnect fd=4
// size=2
//   -> alice: hi
//   -> carol: hi
// sent=2
// size=2