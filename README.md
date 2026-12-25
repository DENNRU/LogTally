# LogTally

LogTally is a C++17 command-line tool that counts log records by severity,
reports malformed lines and ranks recurring errors by exact message text.

## Build and run

Building requires CMake 3.16 or later and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
./build/logtally examples/sample.log 2
```

For Windows with Ninja, run `.\build\logtally.exe examples/sample.log 2`.
With Visual Studio, use `.\build\Release\logtally.exe examples/sample.log 2`.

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
Files may use LF or CRLF. Each malformed line counts once.

The error ranking uses descending frequency and then ascending byte order
of the message. The [sample](examples/sample.log) has this
[expected summary](examples/expected.txt) for a limit of 2.

## Memory and performance

LogTally reads one line at a time. It keeps a count for each distinct error
message and a list of references for ranking. Memory use grows with the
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
