//
// Created by Hwang JeongBin on 12/7/26.
//

#pragma once
#include "connection_v3.h"
#include <cstddef>
#include <vector>
#include <memory>
#include <utility>
#include <string>
#include <string_view>

namespace v3 {
    // 소유: connections
    // 빌리는 것: X
    // 소멸: Server의 타입을 지닌 변수가 스택에서 사라질 때, Server가 사라지면 Connection도 사라짐
    // 돌려주는 참조·포인터: .get()을 통한 raw pointer, accept에서 Connection 참조 타입 반환
    // 왜 이 컨테이너: unique_ptr 이라서 재할당이 일어나도 안전
    class Server {
        using Map = std::unordered_map<int, std::unique_ptr<Connection>>;
    public:
        explicit Server(std::size_t max_queued_bytes) : max_queued_bytes_(max_queued_bytes) {}
        Server(const Server&) = delete;
        Server& operator=(const Server&) = delete;

        Connection& accept(const char* path, std::string peer) {
            std::unique_ptr<Connection> conn = std::make_unique<Connection>(path, std::move(peer), max_queued_bytes_);
            int fd = conn->fd();
            std::pair<Map::iterator, bool> it = connections_.try_emplace(fd, std::move(conn));

            return *it.first->second;
        }

        Connection* find(int fd) {
            Map::iterator it = connections_.find(fd);
            return (it == connections_.end()) ? nullptr : it->second.get();
        }

        const Connection* find(int fd) const {
            Map::const_iterator it = connections_.find(fd);
            return (it == connections_.end()) ? nullptr : it->second.get();
        }

        bool disconnect(int fd) { return connections_.erase(fd) > 0; }

        std::size_t disconnect_overflowed() {
            return std::erase_if(connections_, [](const Map::value_type& kv) {
                return kv.second->overflowed();
            });
        }

        std::size_t size() const { return connections_.size(); }

    private:
        Map connections_;
        std::size_t max_queued_bytes_;
    };

    // 소유: members
    // 빌리는 것: server
    // 소멸: Connection을 타입으로 지닌 변수가 스택에서 사라질 때
    // 돌려주는 참조·포인터: X
    // 왜 이 컨테이너: 값 int를 저장하기 때문에 dangling 위험이 없음
    class ChatRoom {
    public:
        explicit ChatRoom(Server& server) : server_(server) {}

        void join(const Connection& c) { members_.push_back(c.fd()); }

        std::size_t broadcast(std::string_view msg) {
            std::size_t sent = 0;

            std::erase_if(members_, [&](int fd) {
                Connection* c = server_.find(fd);
                if (c == nullptr)
                    return true;

                if (c->enqueue(std::string(msg)))
                    ++sent;
                return false;
            });

            return sent;
        }

        // std::size_t size() const: count_if로, 끊긴 멤버는 세지 않음
        std::size_t size() const {
            return static_cast<std::size_t>(std::count_if(members_.begin(), members_.end(),[this](int fd) {
                return server_.find(fd) != nullptr;
            }));
        }

    private:
        Server& server_;
        std::vector<int> members_;
    };
}