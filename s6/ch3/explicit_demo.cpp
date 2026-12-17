//
// Created by Hwang JeongBin on 12/17/26.
//

#include <iostream>

struct Seconds {
    Seconds(double v) : value(v) {}
    double value;
};

struct Meters {
    explicit Meters(double v) : value(v) {}
    double value;
};

void wait_for(Seconds s) {
    std::cout << "wait " << s.value << '\n';
}

void walk(Meters m) {
    std::cout << "walk " << m.value << '\n';
}

int main() {
    double distance = 3.5;
    wait_for(distance);
    walk(Meters{distance});
}