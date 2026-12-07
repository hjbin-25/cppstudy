//
// Created by Hwang JeongBin on 12/7/26.
//

#include <iostream>
#include <memory>
#include <string>
#include <utility>

class Holder {
public:
    explicit Holder(std::string s) : p_(std::make_unique<std::string>(std::move(s))) {}

    std::string* get() const { return p_.get(); }

private:
    std::unique_ptr<std::string> p_;
};

void inspect(const Holder& h) {
    *h.get() = "changed";
}

int main() {
    Holder h("original");
    inspect(h);
    std::cout << *h.get() << "\n";
}

// changed