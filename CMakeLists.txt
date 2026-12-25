cmake_minimum_required(VERSION 3.16)
project(LogTally LANGUAGES CXX)

add_executable(logtally src/main.cpp)
set_target_properties(logtally PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
