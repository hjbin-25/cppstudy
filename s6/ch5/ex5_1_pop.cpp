//
// Created by Hwang JeongBin on 12/17/26.
//

#include <array>
#include <cstddef>
#include <iostream>
#include <optional>

// std::optional<T> pop_back()을 더한다. 마지막 원소를 꺼내 돌려주고, 비어 있으면 std::nullopt. 클래스 밖에 정의한다
// 클래스 안에 static_assert(N > 0, …)를 둔다. 크기 0짜리 스택은 쓸모가 없으니 만들지 못하게
// main: FixedStack<int, 2>에 1, 2, 3을 push(셋째의 결과를 출력),
// 그다음 pop_back을 세 번 해서 값 또는 empty를 출력. 마지막에 FixedStack<int, 0>을 만들어 보고 에러를 확인한 뒤 주석 처리

template <typename T, std::size_t N>
class FixedStack {
    static_assert(N > 0, "N must be greater than 0");

public:
    bool push(const T& x);
    std::optional<T> pop_back();
    std::size_t size() const { return size_; }

private:
    std::array<T, N> data_{};
    std::size_t size_ = 0;
};

template <typename T, std::size_t N>
bool FixedStack<T, N>::push(const T& x) {
    if (size_ >= N)
        return false;

    data_[size_++] = x;
    return true;
}

template <typename T, std::size_t N>
std::optional<T> FixedStack<T, N>::pop_back() {
    return size_ == 0 ? std::nullopt : std::optional(data_[size_--]);
}

int main() {
    FixedStack<int, 2> fs;
    fs.push(1);
    fs.push(2);
    bool third = fs.push(3);
    std::cout << third << "\n\n";

    for (int i = 0; i < 3; ++i) {
        std::optional<int> pop = fs.pop_back();
        std::cout << ((pop == std::nullopt) ? "empty" : std::to_string(*pop)) << "\n";
    }

    // FixedStack<int, 0> s;
}