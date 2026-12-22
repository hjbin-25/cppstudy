//
// Created by Hwang JeongBin on 12/22/26.
//

#include "ch8/unique_handle.h"

#include <cstdio>
#include <iostream>
#include <utility>

struct FileTraits {
    using handle_type = std::FILE*;
    static constexpr handle_type invalid() noexcept { return nullptr; }
    static void close(std::FILE* file) noexcept { std::fclose(file); }
};

using UniqueFile = UniqueHandle<FileTraits>;

int main() {
    UniqueFile file{std::tmpfile()};

    if (!file.get())
        return 1;
    std::fputs("abc", file.get());
    std::cout << static_cast<bool>(file) << "\n";
    std::cout << std::ftell(file.get()) << "\n";

    UniqueFile file2 = std::move(file);
    std::fputs("abc", file2.get());
    std::cout << static_cast<bool>(file2) << "\n";
    std::cout << std::ftell(file2.get()) << "\n";

    std::cout << static_cast<bool>(file) << " " << static_cast<bool>(file2) << "\n";
}