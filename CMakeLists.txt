cmake_minimum_required(VERSION 3.16)
project(LR3 LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Build with code coverage flags" ON)
find_package(GTest QUIET)
find_package(benchmark QUIET)

set(STRUCTURE_SOURCES
    structures/Array.cpp structures/ForwardList.cpp structures/DoublyList.cpp
    structures/Queue.cpp structures/Stack.cpp structures/HashTable.cpp
    structures/AVLTree.cpp structures/StringSet.cpp
    serialization/Serialization.cpp)
add_library(lr3lib ${STRUCTURE_SOURCES})
target_include_directories(lr3lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/structures ${CMAKE_CURRENT_SOURCE_DIR}/serialization)
target_compile_options(lr3lib PRIVATE -Wall -Wextra -Wpedantic)

if(ENABLE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lr3lib PUBLIC --coverage -O0 -g)
    target_link_options(lr3lib PUBLIC --coverage)
endif()

add_executable(lr3 main.cpp)
target_link_libraries(lr3 PRIVATE lr3lib)

enable_testing()
if(GTest_FOUND)
    add_executable(lr3_tests tests/GoogleTests.cpp tests/DemoEntry.cpp)
    target_link_libraries(lr3_tests PRIVATE lr3lib GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(lr3_tests)
else()
    message(WARNING "Google Test not found: install libgtest-dev to build the unit tests")
endif()

if(benchmark_FOUND)
    add_executable(lr3_benchmark benchmark/Benchmark.cpp)
    target_link_libraries(lr3_benchmark PRIVATE lr3lib benchmark::benchmark_main)
else()
    message(WARNING "Google Benchmark not found: install libbenchmark-dev to build the benchmark")
endif()

find_program(GCOVR_EXECUTABLE gcovr)
if(GCOVR_EXECUTABLE AND GTest_FOUND)
    # Run the unit tests first so that fresh .gcda files are created.
    # gcovr's default root filter includes the project sources; only files
    # that are not part of the implementation are excluded from the metric.
    add_custom_target(coverage_html
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        COMMAND ${GCOVR_EXECUTABLE}
                --root=${CMAKE_SOURCE_DIR}
                --object-directory=${CMAKE_BINARY_DIR}
                --html-details=${CMAKE_BINARY_DIR}/coverage.html
                "--exclude=.*main[.]cpp$"
                "--exclude=.*/tests/.*"
                "--exclude=.*/benchmark/.*"
                --fail-under-line=85
        WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
        COMMENT "Running tests and creating HTML coverage report"
        VERBATIM)
    add_dependencies(coverage_html lr3_tests)
elseif(NOT GCOVR_EXECUTABLE)
    message(WARNING "gcovr not found: install gcovr to enable coverage_html")
elseif(NOT GTest_FOUND)
    message(WARNING "Google Test not found: coverage_html requires the unit tests")
endif()

# Static analysis with clang-tidy (required by the laboratory guide).
find_program(CLANG_TIDY_EXECUTABLE clang-tidy)
if(CLANG_TIDY_EXECUTABLE)
    set(CLANG_TIDY_SOURCES ${STRUCTURE_SOURCES} main.cpp)
    add_custom_target(lint
        COMMAND ${CLANG_TIDY_EXECUTABLE}
                -quiet
                -checks=clang-analyzer-*,bugprone-*,modernize-*,-modernize-use-trailing-return-type
                "-header-filter=.*"
                ${CLANG_TIDY_SOURCES}
                -- -std=c++17
                   -I${CMAKE_CURRENT_SOURCE_DIR}/structures
                   -I${CMAKE_CURRENT_SOURCE_DIR}/serialization
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Running clang-tidy"
        VERBATIM)
else()
    message(STATUS "clang-tidy not found: install it to enable the lint target")
endif()

# Go implementation, tests, text serialization and HTML coverage report.
find_program(GO_EXECUTABLE go)
if(GO_EXECUTABLE)
    add_custom_target(go_test
        COMMAND ${GO_EXECUTABLE} test ./...
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/go
        COMMENT "Running Go unit tests")
    add_custom_target(go_coverage
        COMMAND ${GO_EXECUTABLE} test -coverprofile=coverage.out ./...
        COMMAND ${GO_EXECUTABLE} tool cover -html=coverage.out -o coverage.html
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/go
        COMMENT "Creating Go HTML coverage report")
    add_custom_target(go_lint
        COMMAND ${GO_EXECUTABLE} vet ./...
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/go
        COMMENT "Running go vet")
else()
    message(STATUS "Go not found: Go targets are disabled")
endif()
