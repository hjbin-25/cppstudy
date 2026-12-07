//
// Created by Hwang JeongBin on 12/7/26.
//

#include "server_v3.h"
#include <iostream>

int main() {
    v3::Server server(1024);
    v3::ChatRoom room(server);
    v3::Connection& alice = server.accept("/dev/null", "alice");
    room.join(alice);
    int alice_fd = alice.fd();

    server.disconnect(alice_fd);
    v3::Connection& mallory = server.accept("/dev/null", "mallory");

    std::cout << std::boolalpha;
    std::cout << "reused fd: " << (mallory.fd() == alice_fd) << "\n";
    std::cout << "room size=" << room.size() << "\n";
    std::cout << "sent=" << room.broadcast("secret") << "\n";
    std::cout << "mallory queued=" << mallory.queued_messages() << "\n";
}

// reused fd: true
// room size=1
// sent=1
// mallory queued=1