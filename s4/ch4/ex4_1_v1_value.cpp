//
// Created by 황정빈 on 11/30/26.
//

#include "server_by_value.h"
#include "from_s3/server_v1.h"
#include <iostream>
#include <string>

int main() {
    {
        v1::Server s1;
        Connection& alice = s1.accept("/dev/null", "alice");

        for (std::size_t n = 0; n < 10; ++n)
            s1.accept("/dev/null", "user");

        std::cout << "alice.peer()=" << alice.peer() << std::endl;
    }
    {
        byvalue::Server s2;
        Connection& alice = s2.accept("/dev/null", "alice");
        for (std::size_t n = 0; n < 10; ++n)
            s2.accept("/dev/null", "user");

        std::cout << "alice.fd()=" << alice.fd() << std::endl;
    }
}