//
// Created by Hwang JeongBin on 12/7/26.
//

#include "base/connection.h"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main() {
    std::cout << std::boolalpha;

    std::vector<std::unique_ptr<Connection>> conns;
    conns.push_back(std::make_unique<Connection>("/dev/null", "carol"));
    conns.push_back(std::make_unique<Connection>("/dev/null", "alice"));
    conns.push_back(std::make_unique<Connection>("/dev/null", "bob"));
    const Connection* carol = conns[0].get();

    std::vector<std::unique_ptr<Connection>>::iterator it =
        std::find_if(conns.begin(), conns.end(), [](const std::unique_ptr<Connection>& c) {
            return c->peer() == "bob";
        });
    std::cout << "find_if bob: " << (it != conns.end()) << "\n";

    std::ptrdiff_t long_names = std::count_if(conns.begin(), conns.end(), [](const std::unique_ptr<Connection>& c) {
        return c->peer().size() >= 5;
    });
    std::cout << "count_if size>=5: " << long_names << "\n";

    bool has_dave = std::any_of(conns.begin(), conns.end(), [](const std::unique_ptr<Connection>& c) {
        return c->peer() == "dave";
    });
    std::cout << "any_of dave: " << has_dave << "\n";

    std::sort(conns.begin(), conns.end(), [](const std::unique_ptr<Connection>& a, const std::unique_ptr<Connection>& b) {
        return a->peer() < b->peer();
    });
    for (const std::unique_ptr<Connection>& c : conns)
        std::cout << c->peer() << " ";
    std::cout << "\n";

    std::cout << "carol ptr still carol: " << carol->peer() << "\n";
    std::cout << "conns[0] is now: " << conns[0]->peer() << "\n";
}

// find_if bob: true
// count_if size>=5: 2
// any_of dave: false
// alice bob carol
// carol ptr still carol: carol
// conns[0] is now: alice