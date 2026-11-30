//
// Created by 황정빈 on 11/30/26.
//

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int g_copies = 0;

class Item {
public:
    explicit Item(const std::string name) : name_(name) {}
    Item(const Item& other) : name_(other.name_) { g_copies++; }
    Item(const Item&& other) noexcept = default;
    Item& operator=(const Item& other) = default;
    Item& operator=(Item&& other) noexcept = default;

    const std::string& name() const { return name_; }

private:
    std::string name_;
};

int main() {
    std::vector<Item> v;
    v.reserve(4);
    v.emplace_back("alice");
    v.emplace_back("bob");
    v.emplace_back("carol");
    v.emplace_back("bob");

    g_copies = 0;
    std::ptrdiff_t n1 = std::count_if(v.begin(), v.end(), [](Item it) { return it.name() == "bob"; });
    std::cout << "by value:  count=" << n1 << " copies=" << g_copies << "\n";

    g_copies = 0;
    std::ptrdiff_t n2 = std::count_if(v.begin(), v.end(), [](const Item& it) { return it.name() == "bob"; });
    std::cout << "by const&:  count=" << n1 << " copies=" << g_copies << "\n";
}

// by value:  count=2 copies=4
// by const&:  count=2 copies=0