cmake_minimum_required(VERSION 3.16)
project(LogTally LANGUAGES CXX)

add_executable(logtally src/main.cpp src/analyzer.cpp)
set_target_properties(logtally PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME cli
        COMMAND ${CMAKE_COMMAND}
            "-DLOGTALLY=$<TARGET_FILE:logtally>"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/cli.cmake"
    )
endif()
