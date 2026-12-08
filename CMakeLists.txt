cmake_minimum_required(VERSION 3.10)
project(tides C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Options for quality checks
option(BUILD_TESTS "Build unit tests" ON)
option(ENABLE_SANITIZERS "Enable AddressSanitizer and UBSan" OFF)
option(ENABLE_COVERAGE "Enable code coverage" OFF)

# Common compile options
set(COMMON_C_FLAGS "-Wall -Wextra -std=c11 -g")
if(ENABLE_SANITIZERS)
    set(COMMON_C_FLAGS "${COMMON_C_FLAGS} -fsanitize=address,undefined -fno-omit-frame-pointer")
endif()
if(ENABLE_COVERAGE)
    set(COMMON_C_FLAGS "${COMMON_C_FLAGS} --coverage")
endif()

add_executable(tides
    src/main.c
    src/date.c
    src/moon.c
    src/solar.c
    src/location.c
    src/tide.c
    src/coefficient.c
    src/tide_calculator.c
    src/evaluation.c
    src/html_report.c
    src/html_template.c
    src/utils.c
)
target_include_directories(tides PRIVATE include)
target_compile_options(tides PRIVATE ${COMMON_C_FLAGS})
target_link_libraries(tides m)

add_executable(tides_eval
    src/evaluation_cli.c
    src/evaluation_main.c
    src/date.c
    src/moon.c
    src/solar.c
    src/location.c
    src/tide.c
    src/coefficient.c
    src/tide_calculator.c
    src/evaluation.c
    src/html_report.c
    src/html_template.c
    src/utils.c
)
target_include_directories(tides_eval PRIVATE include)
target_compile_options(tides_eval PRIVATE ${COMMON_C_FLAGS})
target_link_libraries(tides_eval m)

add_executable(tides_html
    src/html_report_cli.c
    src/html_report_main.c
    src/date.c
    src/moon.c
    src/solar.c
    src/location.c
    src/tide.c
    src/coefficient.c
    src/tide_calculator.c
    src/evaluation.c
    src/html_report.c
    src/html_template.c
    src/utils.c
)
target_include_directories(tides_html PRIVATE include)
target_compile_options(tides_html PRIVATE ${COMMON_C_FLAGS})
target_link_libraries(tides_html m)

if(BUILD_TESTS)
    add_executable(run_tests
        tests/run_tests.c
        tests/test_date.c
        tests/test_moon.c
        tests/test_solar.c
        tests/test_location.c
        tests/test_coefficient.c
        tests/test_tide.c
        tests/test_tide_calculator.c
        tests/test_evaluation.c
        tests/test_html_report.c
        tests/test_html_template.c
        tests/test_utils.c
        tests/test_integration.c
        tests/test_integration_cli.c
        src/date.c
        src/moon.c
        src/solar.c
        src/location.c
        src/tide.c
        src/coefficient.c
        src/tide_calculator.c
        src/evaluation.c
        src/html_report.c
        src/html_template.c
        src/utils.c
    )
    target_include_directories(run_tests PRIVATE include tests tests/support)
    target_compile_options(run_tests PRIVATE ${COMMON_C_FLAGS})
    target_link_libraries(run_tests m)

    # Custom targets for quality pipeline
    add_custom_target(test
        COMMAND ./run_tests
        DEPENDS run_tests
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Running unit tests"
    )

    # Format check target (requires clang-format)
    find_program(CLANG_FORMAT clang-format)
    if(CLANG_FORMAT)
        add_custom_target(format-check
            COMMAND ${CLANG_FORMAT} --dry-run --Werror
                src/*.c include/*.h tests/*.c tests/support/*.h
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Checking code formatting with clang-format"
        )
        add_custom_target(format
            COMMAND ${CLANG_FORMAT} -i
                src/*.c include/*.h tests/*.c tests/support/*.h
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Applying code formatting with clang-format"
        )
    endif()

    # Lint target (requires clang-tidy)
    find_program(CLANG_TIDY clang-tidy)
    if(CLANG_TIDY)
        add_custom_target(lint
            COMMAND ${CLANG_TIDY}
                src/*.c tests/*.c
                -- -Iinclude -Itests/support -std=c11
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Running clang-tidy static analysis"
        )
    endif()

    # Cppcheck target
    find_program(CPPCHECK cppcheck)
    if(CPPCHECK)
        add_custom_target(cppcheck
            COMMAND ${CPPCHECK} --enable=all --suppress=missingIncludeSystem --suppress=staticFunction
                -Iinclude -Itests/support --std=c11 src tests
            WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
            COMMENT "Running cppcheck static analysis"
        )
    endif()

    # Sanitize target (requires sanitizers enabled at configure time)
    if(ENABLE_SANITIZERS)
        add_custom_target(sanitize
            COMMAND ./run_tests
            DEPENDS run_tests
            WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
            COMMENT "Running tests with AddressSanitizer and UBSan"
        )
    endif()

    # Quality target - runs all checks
    add_custom_target(quality
        DEPENDS format-check lint cppcheck test
        COMMENT "Running full quality pipeline"
    )
    if(ENABLE_SANITIZERS)
        add_dependencies(quality sanitize)
    endif()

    # Coverage target (requires gcovr)
    if(ENABLE_COVERAGE)
        find_program(GCOVR gcovr)
        if(GCOVR)
            add_custom_target(coverage
                COMMAND ./run_tests
                COMMAND ${GCOVR} --root ${CMAKE_SOURCE_DIR} --filter src/ --filter include/ --exclude tests/ --print-summary --sort uncovered-percent
                DEPENDS run_tests
                WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
                COMMENT "Generating coverage report"
            )
            add_custom_target(coverage-html
                COMMAND ./run_tests
                COMMAND ${GCOVR} --root ${CMAKE_SOURCE_DIR} --filter src/ --filter include/ --exclude tests/ --html --html-details -o ${CMAKE_BINARY_DIR}/coverage/index.html
                DEPENDS run_tests
                WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
                COMMENT "Generating HTML coverage report"
            )
        endif()
    endif()
endif()
