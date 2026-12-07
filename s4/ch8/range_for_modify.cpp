//
// Created by Hwang JeongBin on 12/7/26.
//

#include <iostream>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> queue{"a", "b"};
    for (const std::string& job : queue) {
        if (job == "a")
            queue.push_back("a-followup");
        std::cout << job << "\n";
    }
}