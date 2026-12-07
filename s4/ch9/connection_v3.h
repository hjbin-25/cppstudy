//
// Created by Hwang JeongBin on 12/7/26.
//

#pragma once
#include "base/fd.h"
#include <cstddef>
#include <deque>
#include <string>
#include <utility>

namespace v3 {
    // 소유: fd, peer, sendq
    // 빌리는 것: X
    // 소멸: Connection을 소유한 unique_ptr이 해제될 때
    // 돌려주는 참조·포인터: peer에서 Connection이 살아있으면 유효
    // 왜 이 컨테이너: FIFO, 앞의 데이터의 순서가 보장됨, pop_front()가 O(1)
    class Connection {
    public:
        Connection(const char* path, std::string peer, std::size_t max_queued_bytes) :
            fd_(path), peer_(std::move(peer)), max_queued_bytes_(max_queued_bytes) {}

        int fd() const { return fd_.get(); }

        const std::string& peer() const { return peer_; }

        bool enqueue(std::string msg) {
            if (overflowed_)
                return false;

            if (max_queued_bytes_ < queued_bytes_ + msg.size()) {
                overflowed_ = true;
                return false;
            }

            queued_bytes_ += msg.size();
            sendq_.push_back(std::move(msg));
            return true;
        }

        std::size_t flush(std::size_t budget) {
            std::size_t sent = 0;

            while (!sendq_.empty() && sent < budget) {
                const std::string& front = sendq_.front();
                std::size_t left = front.size() - front_offset_;
                std::size_t n = (left < budget - sent) ? left : budget - sent;
                sent += n;
                front_offset_ += n;

                if (front.size() == front_offset_) {
                    sendq_.pop_front();
                    front_offset_ = 0;
                }
            }

            queued_bytes_ -= sent;
            return sent;
        }

        std::size_t queued_bytes() const { return queued_bytes_; }

        std::size_t queued_messages() const { return sendq_.size(); }

        bool overflowed() const { return overflowed_; }

    private:
        Fd fd_;
        std::string peer_;
        std::deque<std::string> sendq_;
        std::size_t front_offset_ = 0;
        std::size_t queued_bytes_ = 0;
        std::size_t max_queued_bytes_;
        bool overflowed_ = false;
    };
}