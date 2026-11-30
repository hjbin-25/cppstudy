//
// Created by 황정빈 on 11/30/26.
//

#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Noisy {
public:
    explicit Noisy(std::string name) : name_(std::move(name)) {}
    Noisy(const Noisy&) = delete;
    Noisy& operator=(const Noisy&) = delete;
    Noisy(Noisy&& other) noexcept : name_(std::move(other.name_)) {}
    Noisy& operator=(Noisy&&) = delete;
    ~Noisy() {
        if (!name_.empty())
            std::cout << "~" << name_ << "\n";
    }

private:
    std::string name_;
};

int main() {
    std::vector<Noisy> v;
    v.reserve(3);
    v.emplace_back("a");
    v.emplace_back("b");
    v.emplace_back("c");
    std::cout << "end of main\n";
}