#include "analyzer.hpp"

#include <algorithm>
#include <functional>
#include <istream>
#include <map>
#include <ostream>
#include <string>
#include <string_view>
#include <vector>

struct Summary
{
    std::size_t info = 0;
    std::size_t warn = 0;
    std::size_t error = 0;
    std::size_t invalid = 0;
    std::map<std::string, std::size_t, std::less<>> messages;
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
        const auto message = std::string_view(line).substr(separator + 1);
        const auto group = summary.messages.lower_bound(message);
        if (group == summary.messages.end() || group->first != message)
            summary.messages.emplace_hint(group, message, 1);
        else
            ++group->second;
    }
    else
        ++summary.invalid;
}

void printSummary(const Summary& summary, std::ostream& output, std::size_t limit)
{
    output << "INFO: " << summary.info << '\n'
              << "WARN: " << summary.warn << '\n'
              << "ERROR: " << summary.error << '\n'
              << "Invalid: " << summary.invalid << '\n'
              << "Top errors:\n";

    if (limit == 0)
        return;

    const auto better = [](auto left, auto right) {
        if (left->second != right->second)
            return left->second > right->second;
        return left->first < right->first;
    };

    std::vector<decltype(summary.messages.cbegin())> ranked;
    ranked.reserve(std::min(limit, summary.messages.size()));
    for (auto it = summary.messages.begin(); it != summary.messages.end(); ++it)
    {
        if (ranked.size() == limit)
        {
            if (!better(it, ranked.front()))
                continue;
            std::pop_heap(ranked.begin(), ranked.end(), better);
            ranked.pop_back();
        }
        ranked.push_back(it);
        std::push_heap(ranked.begin(), ranked.end(), better);
    }

    std::sort_heap(ranked.begin(), ranked.end(), better);
    for (auto it : ranked)
        output << it->second << ' ' << it->first << '\n';
}

bool analyze(std::istream& input, std::ostream& output, std::size_t limit)
{
    Summary summary;
    std::string line;
    while (std::getline(input, line))
    {
        if (!input.eof() && !line.empty() && line.back() == '\r')
            line.pop_back();
        countLine(summary, line);
    }
    if (input.bad() || !input.eof())
        return false;
    printSummary(summary, output, limit);
    return true;
}
