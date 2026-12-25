#include "analyzer.hpp"

#include <sstream>

class FailingBuffer : public std::stringbuf
{
public:
    FailingBuffer() : std::stringbuf("2026-01-02T03:04:05 ERROR Timeout\n") {}

protected:
    int_type underflow() override
    {
        throw std::ios_base::failure("Read failed");
    }
};

int main()
{
    FailingBuffer buffer;
    std::istream input(&buffer);
    std::ostringstream output;
    if (analyze(input, output, 10) || !input.bad() || !output.str().empty())
        return 1;
}
