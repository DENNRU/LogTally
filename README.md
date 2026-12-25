# LogTally

LogTally is a C++17 command-line tool that counts log records by severity,
reports malformed lines and ranks recurring errors by exact message text.

## Build and run

Building requires CMake 3.16 or later and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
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
