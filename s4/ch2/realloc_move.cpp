//
// Created by 황정빈 on 11/30/26.
//

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int g_copies = 0;
int g_moves = 0;

class Item {
public:
    explicit Item(std::string name) : name_(name) {}
    Item(const Item& other) : name_(other.name_) { ++g_copies; }
    Item(Item&& other) noexcept : name_(std::move(other.name_)) { ++g_moves; }
    Item& operator=(const Item& item) = default;
    Item& operator=(Item&& item) noexcept = default;

private:
    std::string name_;
};

int main() {
    std::vector<Item> v;
    v.reserve(2);
    v.emplace_back("a");
    v.emplace_back("b");
    std::cout << "before: copies=" << g_copies << " moves=" << g_moves << "\n";

    v.emplace_back("c");
    std::cout << "after: copies=" << g_copies << " moves=" << g_moves << "\n";
}

// before: copies=0 moves=0
// after: copies=0 moves=2