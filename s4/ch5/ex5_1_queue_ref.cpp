//
// Created by 황정빈 on 11/30/26.
//

#include <deque>
#include <iostream>
#include <string>
#include <vector>

int main() {
    {
        std::deque<std::string> q;
        q.push_back("long message, long enough to live on the heap");
        const std::string& front = q.front();

        for (int i = 0; i < 100; ++i)
            q.push_back("queued " + std::to_string(i));

        std::cout << "deque:  " << front << std::endl;
    }
    {
        std::vector<std::string> v;
        v.push_back("long message, long enough to live on the heap");
        const std::string& before = v[0];

        for (int i = 1; i < 100; ++i)
            v.push_back("queued " + std::to_string(i));
        std::cout << "before: " << before << std::endl;
    }
}