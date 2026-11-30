//
// Created by 황정빈 on 11/30/26.
//

#include <iostream>
#include <string>
#include <utility>
#include <vector>

int g_constructs = 0;
int g_copies = 0;
int g_moves = 0;

class Item {
public:
    explicit Item(std::string name) : name_(name) { ++g_constructs; }
    Item(const Item& other) : name_(other.name_) { ++g_copies; }
    Item(Item&& other) noexcept : name_(std::move(other.name_)) { ++g_moves; }
    Item& operator=(const Item& other) = default;
    Item& operator=(Item&& other) noexcept = default;

private:
    std::string name_;
};

void report(const char* label) {
    std::cout << label << ": construct=" << g_constructs << " copy=" << g_copies << " move=" << g_moves << "\n";
    g_constructs = 0;
    g_copies = 0;
    g_moves = 0;
}

int main() {
    std::vector<Item> v;
    v.reserve(10);

    v.push_back(Item("a"));
    report("push_back(Item(\"a\"))");

    v.emplace_back("b");
    report("emplace_back(\"b\")   ");

    Item c("c");
    report("Item c(\"c\")         ");

    v.push_back(c);
    report("push_back(c)        ");

    v.push_back(std::move(c));
    report("push_back(move(c))  ");
}

// push_back(Item("b")): construct=1 copy=0 move=1
// emplace_back("b")   : construct=1 copy=0 move=0
// Item c("c")         : construct=1 copy=0 move=0
// push_back(c)        : construct=0 copy=1 move=0
// push_back(move(c))  : construct=0 copy=0 move=1