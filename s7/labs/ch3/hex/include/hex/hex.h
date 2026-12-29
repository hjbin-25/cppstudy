//
// Created by Hwang JeongBin on 12/29/26.
//

#pragma once

#include <cstddef>
#include <iosfwd>
#include <span>

void print_hex(std::ostream& out, std::span<const std::byte> bytes);