//
// Created by 황정빈 on 11/30/26.
//

#pragma once
#include "base/connection.h"
#include <vector>
#include <string>
#include <iostream>
#include <cstddef>

namespace byvalue {
    class Server {
    public:
        Server() = default;
        Server(const Server&) = delete;
        Server& operator=(const Server&) = delete;

        Connection& accept(const char* path, std::string peer) {
            return connections_.emplace_back(path, std::move(peer));
        }

        bool disconnect(int fd) {
            std::cout << "disconnect fd=" << fd << "\n";
            return std::erase_if(connections_, [fd](const Connection& c) {
                return c.fd() == fd;
            }) > 0;
        }

        std::size_t size() const {
            return connections_.size();
        }

    private:
        std::vector<Connection> connections_;
    };
}