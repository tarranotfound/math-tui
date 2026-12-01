set(input_file "${CMAKE_CURRENT_BINARY_DIR}/stdin-expression.txt")
file(WRITE "${input_file}" "8 - 3 * 2\n")

execute_process(
    COMMAND "${PROGRAM}" -
    INPUT_FILE "${input_file}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error
)

if(NOT result EQUAL 0)
    message(FATAL_ERROR "stdin calculation failed: ${error}")
endif()
if(NOT output STREQUAL "2\n")
    message(FATAL_ERROR "expected '2\\n' from stdin calculation, got '${output}'")
endif()
