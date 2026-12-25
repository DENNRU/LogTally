# LogTally

LogTally is a C++17 command-line tool that counts log records by severity,
reports malformed lines and ranks recurring errors by exact message text.

## Build and run

Building requires CMake 3.16 or later and a C++17 compiler. Run the
commands from the repository root. Start with a new build directory
when switching compilers or generators.

### Linux

With GCC or Clang installed, configure a Release build and run the tests.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/logtally examples/sample.log 2
```

### Windows

With Visual Studio and its C++ desktop development tools installed, run
these commands in PowerShell. Choose the Release configuration at build
and test time.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\logtally.exe examples/sample.log 2
```

For Ninja, use the Linux build commands with `-G Ninja` added to the
configure step. Run `.\build\logtally.exe examples/sample.log 2`.

### Usage

The syntax is `logtally <file> [N]`. The optional limit defaults to 10.
Use 0 for counts only. Invalid arguments return exit code 2.
File open and read failures return 1. Both diagnostics go to standard error.

## Log format

Each line has a timestamp, a level and a message, separated by single ASCII spaces.

```text
2026-01-02T03:04:05 ERROR Connection refused
```

The timestamp uses `YYYY-MM-DDTHH:MM:SS` with a valid Gregorian date
and 24-hour time. Levels are case-sensitive and limited to `INFO`, `WARN`
and `ERROR`. The message must contain a character other than a space or tab.
Leading and trailing spaces in the message count toward its identity.
Files may use LF or CRLF. The final line may omit its line ending.
A carriage return at the end of an unterminated message is part of its text.
Each malformed line counts once.

The error ranking uses descending frequency and then ascending byte order
of the message. The [sample](examples/sample.log) has this
[expected summary](examples/expected.txt) for a limit of 2.

```text
INFO: 1
WARN: 1
ERROR: 5
Invalid: 1
Top errors:
2 Connection refused
2 Timeout
```

The sample has three distinct errors. Both displayed messages occur twice,
so alphabetical order puts `Connection refused` first. The limit excludes
the single `Disk full` record from the ranking.

## Memory and performance

LogTally reads one line at a time. It keeps a count for each distinct error
message and up to N references for ranking. Memory use grows with the
number of unique error groups, the length of their messages and the longest
input line. A small N still requires counting every group.

On Windows 11 (build 22631) with an Intel Core i9-14900HX, the Release build
processed a synthetic 100,000,000-byte file in **0.673 seconds** (median).
The build used CMake 4.5.1, Ninja 1.13.2 and Zig 0.14.1 (Clang 19.1.7).

The file contained 2,000 repetitions of a block of 1,000 LF-terminated
ERROR records. Each block used the timestamp above and messages from
`Connection refused 0000` through `Connection refused 0999`.

The command was `.\build\logtally.exe data\benchmark.log 10`.
Python's `time.perf_counter` measured elapsed time including process startup,
file reading and captured output. File generation was outside the timed runs.
After one warm-up, five runs took 0.688, 0.673, 0.678, 0.661 and 0.661 seconds.
The file cache was left in place between runs.

### Effect of unique error counts

These measurements used commit `9c566f4`, before the change to look up
repeated messages without allocating a temporary string.

On the same machine and toolchain, each input contained 1,000,000 ERROR
records (52,000,000 bytes). The same block of messages was repeated to
fill the file, using six-digit suffixes starting at 000000. Each message
occurred equally often. The command was `.\build\logtally.exe data\groups.log 10`.

The table shows medians of five runs after one warm-up. A Python process
measured elapsed time and polled the Windows process peak working set
using `GetProcessMemoryInfo`. The peak includes the executable and runtime.

| Unique messages | Time (s) | Peak working set (MiB) |
| ---: | ---: | ---: |
| 1 | 0.196 | 4.2 |
| 1,000 | 0.297 | 4.2 |
| 100,000 | 0.415 | 16.2 |
| 1,000,000 | 0.783 | 126.5 |

With one million unique messages, the earlier implementation stored a
ranking reference for every group. It used 134.2 MiB and took 0.746 seconds
in the same experiment. Limiting the ranking to 10 references saved
7.7 MiB in that case. The counts for all one million groups still fit in memory.
