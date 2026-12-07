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
#include <unordered_map>
#include <algorithm>

namespace v3 {
    // 소유: Connection 전부. connections_의 값인 unique_ptr이 소유하고, 키는 그 Connection의 fd
    // 빌리는 것: 없음
    // 소멸: Server는 만든 쪽 스코프가 끝나면 소멸. 이때 connections_가 소멸하면서 남은 Connection도 모두 소멸(fd close)
    //       개별 Connection은 disconnect / disconnect_overflowed가 맵에서 지울 때 소멸
    // 돌려주는 참조·포인터: accept의 Connection&, find의 Connection* / const Connection*
    //   → 그 fd의 연결이 disconnect 또는 disconnect_overflowed로 지워지기 전까지, 또는 Server가 소멸하기 전까지 유효
    //   → 다른 연결의 accept·disconnect나 rehash로는 무효가 되지 않음 (Connection은 unique_ptr이 가리키는 힙 객체라 주소 고정)
    // 왜 이 컨테이너: kqueue 이벤트는 fd로 오므로 fd → 연결을 O(1)로 찾아야 함 (unordered_map)
    //   값을 unique_ptr로 둔 이유: Connection 주소를 컨테이너 종류에 기대지 않고 고정하기 위해
    //   (unordered_map은 노드 기반이라 rehash에도 원소 참조가 유지되지만, 나중에 컨테이너를 바꿔도 밖에 준 참조가 깨지지 않게)
    class Server {
        using Map = std::unordered_map<int, std::unique_ptr<Connection>>;
    public:
        explicit Server(std::size_t max_queued_bytes) : max_queued_bytes_(max_queued_bytes) {}
        Server(const Server&) = delete;
        Server& operator=(const Server&) = delete;

        // 연결을 만들어 fd를 키로 넣는다
        // 열려 있는 fd는 번호가 겹치지 않으므로 try_emplace는 항상 성공한다고 보고 결과를 검사하지 않음
        Connection& accept(const char* path, std::string peer) {
            std::unique_ptr<Connection> conn = std::make_unique<Connection>(path, std::move(peer), max_queued_bytes_);
            int fd = conn->fd();   // move 전에 키를 꺼내 둠. 이동 뒤 conn은 null
            std::pair<Map::iterator, bool> it = connections_.try_emplace(fd, std::move(conn));

            return *it.first->second;
        }

        // 없으면 nullptr. operator[]를 쓰지 않는 이유: 없는 키를 null unique_ptr로 만들어 버림
        Connection* find(int fd) {
            Map::iterator it = connections_.find(fd);
            return (it == connections_.end()) ? nullptr : it->second.get();
        }

        // const Server로는 Connection을 고칠 수 없게 const Connection*를 돌려줌
        // (unique_ptr::get()은 const 함수 안에서도 Connection*를 돌려주므로 반환 타입으로 막아야 함)
        const Connection* find(int fd) const {
            Map::const_iterator it = connections_.find(fd);
            return (it == connections_.end()) ? nullptr : it->second.get();
        }

        // 지우면 그 Connection이 소멸하고, 그 연결의 accept 참조와 find 포인터는 이 시점에 무효
        bool disconnect(int fd) { return connections_.erase(fd) > 0; }

        // overflowed로 표시된 연결을 모두 끊고 끊은 수를 돌려줌
        // 이벤트 처리 도중에 지우면 처리 중인 코드가 들고 있던 포인터가 깨지므로,
        // 표시는 enqueue에서 즉시 하고 삭제는 한 바퀴가 끝난 뒤 이 함수로 몰아서 함 (지연 삭제)
        std::size_t disconnect_overflowed() {
            return std::erase_if(connections_, [](const Map::value_type& kv) {
                return kv.second->overflowed();
            });
        }

        std::size_t size() const { return connections_.size(); }

    private:
        Map connections_;
        std::size_t max_queued_bytes_;   // 모든 연결에 주는 송신 큐 상한(바이트)
    };

    // 소유: 멤버의 fd 번호 목록(members_)만. Connection은 소유하지 않음
    // 빌리는 것: Server. Server가 ChatRoom보다 먼저 소멸하면 안 됨 (main에서 Server를 먼저 선언)
    // 소멸: ChatRoom은 만든 쪽 스코프가 끝나면 소멸. Connection과 Server에는 영향 없음
    // 돌려주는 참조·포인터: 없음
    // 왜 이 컨테이너: Connection*를 오래 들면 disconnect 뒤 dangling이 됨. 대신 fd(키)를 들고 쓸 때마다 Server에 물어보면
    //   이미 끊긴 연결은 nullptr로 안전하게 알 수 있음. 순회와 erase_if 위주라 vector<int>
    //   약점: 끊긴 fd 번호를 새 연결이 재사용하면 그 연결을 멤버로 착각함 (깨뜨려 보기 4)
    //   → MMO에서는 재사용하지 않는 세션 ID를 키로 쓸 것
    class ChatRoom {
    public:
        explicit ChatRoom(Server& server) : server_(server) {}

        void join(const Connection& c) { members_.push_back(c.fd()); }

        // 멤버마다 find를 한 번만 하고, 그 결과 하나로 "목록에서 뺄지 / 보낼지"를 정함
        // msg는 빌린 것이라 저장할 수 없으므로 멤버마다 std::string으로 복사해서 큐에 넣음
        // 돌려주는 값: 큐에 넣는 데 성공한 멤버 수. overflowed가 된 연결을 끊는 건 Server가 정함
        std::size_t broadcast(std::string_view msg) {
            std::size_t sent = 0;

            // [&]: sent, msg를 참조로 잡음. 람다가 erase_if 안에서만 쓰이고 끝나므로 안전
            std::erase_if(members_, [&](int fd) {
                Connection* c = server_.find(fd);
                if (c == nullptr)
                    return true;   // 끊긴 멤버는 목록에서 뺌

                if (c->enqueue(std::string(msg)))
                    ++sent;
                return false;
            });

            return sent;
        }

        // 끊긴 멤버는 세지 않음. O(n): 부를 때마다 멤버 전체를 Server에 물어봄
        // const라 끊긴 멤버를 여기서 지울 수는 없고, 정리는 broadcast가 맡음
        // server_가 참조 멤버라서 const 함수 안에서도 const가 아닌 find가 불림 (읽기만 하므로 문제없음)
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