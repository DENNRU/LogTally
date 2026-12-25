# LogTally benchmarks

LogTally reads one line at a time. It keeps a count for each distinct error
message and up to N references for ranking. Memory use grows with the
number of unique error groups, the length of their messages and the longest
input line. A small N still requires counting every group.

The initial benchmark used commit `6cbbb21`. On Windows 11 (build 22631) with an Intel Core i9-14900HX, the Release build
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
