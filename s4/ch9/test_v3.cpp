//
// Created by Hwang JeongBin on 12/7/26.
//

#include "ch9/server_v3.h"
#include <cstddef>
#include <iostream>
#include <string>

int g_failures = 0;

void check(bool ok, const char* what) {
    std::cout << (ok ? "PASS " : "FAIL ") << what << "\n";
    if (!ok)
        ++g_failures;
}

void test_accept_find() {
    v3::Server server(1024);
    v3::Connection& alice = server.accept("/dev/null", "alice");
    int alice_fd = alice.fd();
    for (int i = 0; i < 100; ++i)               // rehash가 일어날 만큼 추가
        server.accept("/dev/null", "user" + std::to_string(i));

    check(server.size() == 101, "accept 101");
    check(server.find(alice_fd) == &alice, "find returns same address after rehash");
    check(alice.peer() == "alice", "accept ref still valid after rehash");
    check(server.find(-1) == nullptr, "find unknown fd -> nullptr");
    check(server.size() == 101, "find does not insert");

    const v3::Server& cserver = server;
    const v3::Connection* c = cserver.find(alice_fd);
    check(c != nullptr && c->peer() == "alice", "const find");

    check(server.disconnect(alice_fd), "disconnect alice");
    check(!server.disconnect(alice_fd), "disconnect twice -> false");
    check(server.find(alice_fd) == nullptr, "find after disconnect -> nullptr");
}

void test_send_queue() {
    v3::Server server(10);                       // 상한 10바이트
    v3::Connection& c = server.accept("/dev/null", "slow");

    check(c.enqueue("hello"), "enqueue 5");
    check(c.enqueue("world"), "enqueue 5 (total 10)");
    check(c.queued_bytes() == 10 && c.queued_messages() == 2, "queued 10 bytes, 2 msgs");

    check(c.flush(3) == 3, "flush 3 (partial front)");
    check(c.queued_bytes() == 7 && c.queued_messages() == 2, "front still queued");
    check(c.flush(4) == 4, "flush 4 (finish front + 2 of next)");
    check(c.queued_bytes() == 3 && c.queued_messages() == 1, "one msg left");

    check(c.enqueue("1234567"), "enqueue 7 (total 10)");
    check(!c.enqueue("x"), "enqueue over limit -> false");
    check(c.overflowed(), "overflowed");
    check(!c.enqueue(""), "after overflow every enqueue -> false");
    check(c.flush(100) == 10, "flush all");
    check(c.queued_bytes() == 0 && c.queued_messages() == 0, "queue empty");
    check(c.flush(100) == 0, "flush empty -> 0");
}

void test_disconnect_overflowed() {
    v3::Server server(4);
    v3::Connection& a = server.accept("/dev/null", "a");
    v3::Connection& b = server.accept("/dev/null", "b");
    int a_fd = a.fd();
    int b_fd = b.fd();
    a.enqueue("12345");                          // 상한 4 초과
    check(server.disconnect_overflowed() == 1, "disconnect_overflowed -> 1");
    check(server.find(a_fd) == nullptr, "a gone");
    check(server.find(b_fd) == &b, "b stays");
    check(server.disconnect_overflowed() == 0, "nothing more");
}

void test_chatroom() {
    v3::Server server(8);                        // Server를 먼저 만듦 → ChatRoom보다 늦게 소멸
    v3::ChatRoom room(server);
    v3::Connection& a = server.accept("/dev/null", "a");
    v3::Connection& b = server.accept("/dev/null", "b");
    v3::Connection& c = server.accept("/dev/null", "c");
    room.join(a);
    room.join(b);
    room.join(c);
    int c_fd = c.fd();
    check(room.size() == 3, "room size 3");

    check(room.broadcast("hi") == 3, "broadcast to 3");
    check(a.queued_messages() == 1 && b.queued_bytes() == 2, "each member got own copy");

    server.disconnect(b.fd());                   // b 참조는 여기서 무효. 이후 b를 쓰지 않음
    check(room.size() == 2, "size skips disconnected");
    check(room.broadcast("yo") == 2, "broadcast skips disconnected");

    check(room.broadcast("12345") == 0, "over limit -> not counted");   // a, c: 4 + 5 > 8
    check(server.disconnect_overflowed() == 2, "server drops 2 slow members");
    check(server.find(c_fd) == nullptr, "c gone");
    check(room.size() == 0, "room empty");
    check(room.broadcast("x") == 0, "broadcast to nobody");
}

int main() {
    test_accept_find();
    test_send_queue();
    test_disconnect_overflowed();
    test_chatroom();
    std::cout << (g_failures == 0 ? "ALL PASS" : "SOME FAILED") << "\n";
    return g_failures == 0 ? 0 : 1;
}