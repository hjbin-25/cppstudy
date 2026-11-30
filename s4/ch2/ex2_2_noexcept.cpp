//
// Created by 황정빈 on 11/30/26.
//

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int g_copies = 0;
int g_moves = 0;

class MayThrow {
public:
    explicit MayThrow(std::string name) : name_(std::move(name)) {}
    MayThrow(const MayThrow& other) : name_(other.name_) { ++g_copies; }
    MayThrow(MayThrow&& other) : name_(std::move(other.name_)) { ++g_moves; }

private:
    std::string name_;
};

class MoveOnlyMayThrow {
public:
    explicit MoveOnlyMayThrow(std::string name) : name_(std::move(name)) {}
    MoveOnlyMayThrow(const MoveOnlyMayThrow& other) = delete;
    MoveOnlyMayThrow(MoveOnlyMayThrow&& other) : name_(std::move(other.name_)) { ++g_moves; }
    MoveOnlyMayThrow& operator=(const MoveOnlyMayThrow& other) = delete;

private:
    std::string name_;
};

int main() {
    std::vector<MayThrow> v1;
    v1.reserve(2);
    v1.emplace_back("a");
    v1.emplace_back("b");
    std::cout << "before: copies=" << g_copies << " moves=" << g_moves << "\n";

    v1.emplace_back("c");
    std::cout << "after:  copies=" << g_copies << " moves=" << g_moves << "\n";

    std::cout << "----------------------------\n";

    g_copies = 0;
    g_moves = 0;

    std::vector<MoveOnlyMayThrow> v2;
    v2.reserve(2);
    v2.emplace_back("a");
    v2.emplace_back("b");
    std::cout << "before: copies=" << g_copies << " moves=" << g_moves << "\n";

    v2.emplace_back("c");
    std::cout << "after:  copies=" << g_copies << " moves=" << g_moves << "\n";
}

// before: copies=0 moves=0
// after:  copies=2 moves=0
// -----------------------------
// before: copies=0 moves=0
// after:  copies=0 moves=2