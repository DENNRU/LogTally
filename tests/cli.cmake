function(check_summary name path expected)
    execute_process(
        COMMAND "${LOGTALLY}" "${path}" ${ARGN}
        RESULT_VARIABLE status
        OUTPUT_VARIABLE output
        ERROR_VARIABLE diagnostic
    )
    if(NOT status EQUAL 0 OR NOT output STREQUAL expected OR NOT diagnostic STREQUAL "")
        message(FATAL_ERROR "${name}: exit ${status}\n${diagnostic}\nExpected:\n${expected}\nActual:\n${output}")
    endif()
endfunction()

set(sample "${CMAKE_CURRENT_LIST_DIR}/../examples/sample.log")
file(READ "${CMAKE_CURRENT_LIST_DIR}/../examples/expected.txt" expected)
string(REPLACE "\r\n" "\n" expected "${expected}")
check_summary(sample "${sample}" "${expected}" 2)
check_summary(default_limit "${sample}" "${expected}1 Disk full\n")
check_summary(zero_limit "${sample}" "INFO: 1\nWARN: 1\nERROR: 5\nInvalid: 1\nTop errors:\n" 0)

set(input "${CMAKE_CURRENT_BINARY_DIR}/test input.log")
file(WRITE "${input}"
    "2026-01-02T03:04:05 ERROR Alpha\n"
    "2026-01-02T03:04:05 ERROR Beta\n"
    "2026-01-02T03:04:05 ERROR Gamma\n"
    "2026-01-02T03:04:05 ERROR Gamma\n"
)
check_summary(replace_lowest "${input}" "INFO: 0\nWARN: 0\nERROR: 4\nInvalid: 0\nTop errors:\n2 Gamma\n1 Alpha\n" 2)
check_summary(oversized_limit "${input}" "INFO: 0\nWARN: 0\nERROR: 4\nInvalid: 0\nTop errors:\n2 Gamma\n1 Alpha\n1 Beta\n" 100)

file(WRITE "${input}"
    "2026-01-02T03:04:05 ERROR Zebra\n"
    "2026-01-02T03:04:05 ERROR Beta\n"
    "2026-01-02T03:04:05 ERROR Alpha\n"
    "2026-01-02T03:04:05 ERROR Gamma\n"
)
check_summary(tied_cutoff "${input}" "INFO: 0\nWARN: 0\nERROR: 4\nInvalid: 0\nTop errors:\n1 Alpha\n1 Beta\n" 2)

configure_file("${sample}" "${input}" @ONLY NEWLINE_STYLE CRLF)
check_summary(crlf "${input}" "${expected}" 2)

file(WRITE "${input}"
    "2026-01-02T03:04:05 ERROR Timeout\n"
    "2026-01-02T03:04:06 ERROR Timeout\r"
)
check_summary(final_cr "${input}" "INFO: 0\nWARN: 0\nERROR: 2\nInvalid: 0\nTop errors:\n1 Timeout\n" 1)

file(WRITE "${input}" "")
check_summary(empty "${input}" "INFO: 0\nWARN: 0\nERROR: 0\nInvalid: 0\nTop errors:\n")

file(WRITE "${input}"
    "\n2023-02-29T00:00:00 INFO Invalid date\n"
    "2024-02-29T24:00:00 WARN Invalid time\n"
    "2024-02-29T00:00:00 DEBUG Invalid level\n"
    "2024-02-29T00:00:00 ERROR  \t\n"
    "2024-02-29T00:00:00 ERROR Timeout \n"
    "2024-02-29T00:00:00 ERROR Timeout"
)
check_summary(malformed "${input}" "INFO: 0\nWARN: 0\nERROR: 2\nInvalid: 5\nTop errors:\n1 Timeout\n1 Timeout \n")

function(check_failure code prefix)
    execute_process(
        COMMAND "${LOGTALLY}" ${ARGN}
        RESULT_VARIABLE status
        OUTPUT_VARIABLE output
        ERROR_VARIABLE diagnostic
    )
    if(NOT status EQUAL code OR NOT output STREQUAL "" OR NOT diagnostic MATCHES "^${prefix}")
        message(FATAL_ERROR "Expected exit ${code} and ${prefix}, got ${status}\n${output}\n${diagnostic}")
    endif()
endfunction()

check_failure(1 "Cannot open file:" "${input}.missing")
check_failure(2 "Usage:")
check_failure(2 "Usage:" "${sample}" 1 2)
foreach(limit IN ITEMS -1 1x 999999999999999999999999)
    check_failure(2 "N must be" "${sample}" "${limit}")
endforeach()
