//
// Created by 황정빈 on 11/30/26.
//

#include <cstddef>
#include <deque>
#include <iostream>
#include <string>

int main() {
    std::cout << std::boolalpha;

    std::deque<std::string> q;
    q.push_back("first message, long enough to live on the heap");
    const std::string& front = q.front();

    for (int i = 0; i < 1000; ++i) {
        q.push_back("back " + std::to_string(i));
        q.push_front("front " + std::to_string(i));
    }

    std::cout << "front ref: " << front << "\n";
    std::cout << "size=" << q.size() << "\n";

    for (int i = 0; i < 1000; ++i)
        q.pop_front();

    std::cout << "front ref after pop_front x1000: " << front << "\n";
    std::cout << "q.front() is same object: " << (&q.front() == &front) << "\n";
}

// front ref: first message, long enough to live on the heap
// size=2001
// front ref after pop_front x1000: first message, long enough to live on the heap
// q.front() is same object: true