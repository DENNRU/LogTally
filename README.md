# LogTally

LogTally is a C++17 command-line log analyzer. It reads a single file line
by line and shows which errors occur most often. It uses only the C++
standard library.

## Features

- Count INFO, WARN and ERROR records and report skipped lines separately.
- Group errors by exact message text and rank the top N by frequency.
- Break ties consistently using the message's byte order.
- Run automated checks with CTest on Linux and Windows.

## Quick start

Install a C++17 compiler, CMake 3.16 or newer and a build tool. See
[requirements.txt](requirements.txt) for the tool list. Run the commands
from the repository root. Use a fresh build directory when changing compilers
or generators.

```sh
git clone https://github.com/DENNRU/LogTally.git
cd LogTally
```

**Linux with GCC or Clang**

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/logtally examples/sample.log 2
```

**Windows with Visual Studio**

Install the **Desktop development with C++** workload and run in PowerShell.

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\logtally.exe examples/sample.log 2
```

**Windows with Ninja**

Use a PowerShell session with Ninja and a C++ compiler on PATH.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
.\build\logtally.exe examples/sample.log 2
```

## Architecture

The CLI validates the arguments and opens the file. The analyzer reads the
stream one line at a time, validates each record and counts exact error
messages in an ordered map. After a successful read, a bounded heap selects
the top N messages for the summary.

| Path | Responsibility |
| --- | --- |
| `src/main.cpp` | CLI arguments, file opening and diagnostics |
| `src/analyzer.cpp`, `src/analyzer.hpp` | Stream parsing, counts and ranking |
| `examples/` | Synthetic input and expected output |
| `docs/benchmarks.md` | Performance measurements and methodology |
| `tests/` | CLI and stream failure checks |
| `CMakeLists.txt` | Build and CTest configuration |
| `.github/workflows/build.yml` | Linux and Windows CI |

Memory grows with the number and length of distinct error messages and the
longest input line. Ranking keeps at most N references, but every distinct
error still needs a counter. See [benchmarks](docs/benchmarks.md) for file
sizes, timings, peak memory and measurement conditions.


## Usage

`logtally <file> [N]` accepts one file path and an optional non-negative
integer. Quote paths containing spaces. The default limit is 10. Set N to 0
for counts only. Errors are ordered by decreasing frequency, then by
ascending byte order of the message.

| Exit code | Meaning |
| --- | --- |
| 0 | Analysis complete, including files with malformed lines |
| 1 | File open or read failure |
| 2 | Invalid arguments |

Diagnostics go to standard error. Each malformed line increments `Invalid`
and is skipped.

## Log format

```text
2026-01-02T03:04:05 ERROR Connection refused
```

Use a valid Gregorian date and 24-hour time in `YYYY-MM-DDTHH:MM:SS`
format, then a case-sensitive level (`INFO`, `WARN` or `ERROR`) and a
message. Separate fields with single ASCII spaces. Messages must contain
a character other than a space or tab. Leading and trailing spaces count
toward message identity.

LF and CRLF are accepted. The last line can omit its terminator. A final
carriage return without a line feed is part of the message.

## Tests

Run CTest after building. Use the command for your generator.

| Generator | Command |
| --- | --- |
| Make or Ninja | `ctest --test-dir build --output-on-failure` |
| Visual Studio | `ctest --test-dir build -C Release --output-on-failure` |

The [sample](examples/sample.log) with N set to 2 should match
[expected.txt](examples/expected.txt) line for line.

```text
INFO: 1
WARN: 1
ERROR: 5
Invalid: 1
Top errors:
2 Connection refused
2 Timeout
```

Try N set to 1 to see only `Connection refused`, or omit N to include
`Disk full`. CTest covers the sample, empty files, CRLF, malformed records,
ranking, argument errors, missing paths and a simulated read failure.

GitHub Actions builds the project and runs CTest on Linux and Windows.
