//
// Created by Hwang JeongBin on 12/21/26.
//

#pragma once

#include <cstddef>

const std::size_t kOldMax = 1024;
inline constexpr std::size_t kNewMax = 1024;

const std::size_t* old_max_addr_in_other();
const std::size_t* new_max_addr_in_other();