#include <algorithm>
#include <charconv>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <vector>

struct Summary
{
    std::size_t info = 0;
    std::size_t warn = 0;
    std::size_t error = 0;
    std::size_t invalid = 0;
    std::map<std::string, std::size_t> messages;
};

bool validTimestamp(std::string_view value)
{
    if (value.size() != 19 || value[4] != '-' || value[7] != '-' ||
        value[10] != 'T' || value[13] != ':' || value[16] != ':')
        return false;

    for (std::size_t i = 0; i < value.size(); ++i)
    {
        if (i == 4 || i == 7 || i == 10 || i == 13 || i == 16)
            continue;
        if (value[i] < '0' || value[i] > '9')
            return false;
    }

    const auto pair = [&](std::size_t i) {
        return (value[i] - '0') * 10 + (value[i + 1] - '0');
    };
    const int year = pair(0) * 100 + pair(2);
    const int month = pair(5);
    const int day = pair(8);
    if (year == 0 || month < 1 || month > 12)
        return false;

    const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leap = year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
    const int lastDay = days[month - 1] + (month == 2 && leap);
    return day >= 1 && day <= lastDay && pair(11) < 24 && pair(14) < 60 && pair(17) < 60;
}

void countLine(Summary& summary, const std::string& line)
{
    const auto separator = line.find(' ', 20);
    if (separator == std::string::npos || line[19] != ' ' ||
        !validTimestamp(std::string_view(line).substr(0, 19)) ||
        line.find_first_not_of(" \t", separator + 1) == std::string::npos)
    {
        ++summary.invalid;
        return;
    }

    const auto level = std::string_view(line).substr(20, separator - 20);
    if (level == "INFO")
        ++summary.info;
    else if (level == "WARN")
        ++summary.warn;
    else if (level == "ERROR")
    {
        ++summary.error;
        ++summary.messages[line.substr(separator + 1)];
    }
    else
        ++summary.invalid;
}

void printSummary(const Summary& summary, std::size_t limit)
{
    std::cout << "INFO: " << summary.info << '\n'
              << "WARN: " << summary.warn << '\n'
              << "ERROR: " << summary.error << '\n'
              << "Invalid: " << summary.invalid << '\n'
              << "Top errors:\n";

    std::vector<std::map<std::string, std::size_t>::const_iterator> ranked;
    ranked.reserve(summary.messages.size());
    for (auto it = summary.messages.begin(); it != summary.messages.end(); ++it)
        ranked.push_back(it);

    const auto end = ranked.begin() + std::min(limit, ranked.size());
    std::partial_sort(ranked.begin(), end, ranked.end(), [](auto left, auto right) {
        if (left->second != right->second)
            return left->second > right->second;
        return left->first < right->first;
    });
    for (auto it = ranked.begin(); it != end; ++it)
        std::cout << (*it)->second << ' ' << (*it)->first << '\n';
}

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

    Summary summary;
    std::string line;
    while (std::getline(input, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        countLine(summary, line);
    }
    if (input.bad() || !input.eof())
    {
        std::cerr << "Cannot read file: " << argv[1] << '\n';
        return 1;
    }
    printSummary(summary, limit);
}
