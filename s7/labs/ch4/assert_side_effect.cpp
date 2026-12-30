//
// Created by Hwang JeongBin on 12/30/26.
//

#include "proto/byte_writer.h"

#include <cassert>
#include <iostream>

int main() {
    ByteWriter writer;
    [[maybe_unused]] const bool ok = writer.write_string("hi");
    assert(ok);
    // assert(writer.write_string("hi"));
    std::cout << "size: " << writer.size() << "\n";
}