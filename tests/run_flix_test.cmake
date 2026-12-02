
if(NOT DEFINED FLIX_EXECUTABLE)
    message(FATAL_ERROR "FLIX_EXECUTABLE was not provided")
endif()

if(NOT DEFINED FLIX_SOURCE)
    message(FATAL_ERROR "FLIX_SOURCE was not provided")
endif()

if(NOT DEFINED EXPECTED_EXIT_CODE)
    message(FATAL_ERROR "EXPECTED_EXIT_CODE was not provided")
endif()

execute_process(
    COMMAND "${FLIX_EXECUTABLE}" "${FLIX_SOURCE}"
    RESULT_VARIABLE ACTUAL_EXIT_CODE
    OUTPUT_VARIABLE ACTUAL_OUTPUT
    ERROR_VARIABLE ACTUAL_ERROR
)

if(NOT "${ACTUAL_EXIT_CODE}" STREQUAL "${EXPECTED_EXIT_CODE}")
    message(
        FATAL_ERROR
        "Unexpected exit code.\n"
        "Expected: ${EXPECTED_EXIT_CODE}\n"
        "Actual: ${ACTUAL_EXIT_CODE}\n"
        "Output:\n${ACTUAL_OUTPUT}\n"
        "Error:\n${ACTUAL_ERROR}"
    )
endif()

if(DEFINED EXPECTED_ERROR AND NOT "${EXPECTED_ERROR}" STREQUAL "")
    string(
        FIND
        "${ACTUAL_ERROR}"
        "${EXPECTED_ERROR}"
        ERROR_POSITION
    )

    if(ERROR_POSITION EQUAL -1)
        message(
            FATAL_ERROR
            "Expected error message was not found: ${EXPECTED_ERROR}\n"
            "Actual error:\n${ACTUAL_ERROR}"
        )
    endif()
endif()

message(STATUS "Flix test passed: ${FLIX_SOURCE}")
