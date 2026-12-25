#include "analyzer.hpp"

#include <charconv>
#include <fstream>
#include <iostream>
#include <string_view>

int main(int argc, char* argv[])
{
    if (argc < 2 || argc > 3)
    {
        std::cerr << "Usage: logtally <file> [N]\n";
        return 2;
    }

    std::size_t limit = 10;
    if (argc == 3)
    {
        const std::string_view value(argv[2]);
        const auto end = value.data() + value.size();
        const auto result = std::from_chars(value.data(), end, limit);
        if (result.ec != std::errc{} || result.ptr != end)
        {
            std::cerr << "N must be a non-negative integer in range.\n";
            return 2;
        }
    }

    std::ifstream input(argv[1], std::ios::binary);
    if (!input)
    {
        std::cerr << "Cannot open file: " << argv[1] << '\n';
        return 1;
    }

    if (!analyze(input, std::cout, limit))
    {
        std::cerr << "Cannot read file: " << argv[1] << '\n';
        return 1;
    }
}
