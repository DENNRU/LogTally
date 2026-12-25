cmake_minimum_required(VERSION 3.16)
project(LogTally LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(logtally src/main.cpp src/analyzer.cpp)

include(CTest)
if(BUILD_TESTING)
    add_executable(read_failure tests/read_failure.cpp src/analyzer.cpp)
    target_include_directories(read_failure PRIVATE src)
    add_test(NAME read_failure COMMAND read_failure)

    add_test(NAME cli
        COMMAND ${CMAKE_COMMAND}
            "-DLOGTALLY=$<TARGET_FILE:logtally>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/cli.cmake"
    )
endif()
