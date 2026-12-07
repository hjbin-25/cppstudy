//
// Created by Hwang JeongBin on 12/7/26.
//

#include <iostream>
#include <string>
#include <string_view>
#include <vector>

int main() {
    std::vector<std::string> names{"long enough to live on the heap", "bob"};
    std::string_view long_view = names[0];
    std::string_view short_view = names[1];

    names.reserve(names.capacity() + 1);

    std::cout << "long_view=" << long_view << std::endl;
    std::cout << "short_view=" << short_view << std::endl;
}

// long_view=long enough to live on the heap
// short_view=