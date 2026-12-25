# LogTally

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

LogTally is a C++17 command-line project for analyzing a single log file.
The first release will count records by severity, report malformed lines,
and rank recurring errors by exact message text.

## Getting started

The initial executable prints the project name. Building it requires CMake
3.16 or later and a C++17 compiler.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Run `./build/logtally` with a single-config generator or
`.\build\Release\logtally.exe` with Visual Studio on Windows.
