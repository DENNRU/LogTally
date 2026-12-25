# LogTally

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
