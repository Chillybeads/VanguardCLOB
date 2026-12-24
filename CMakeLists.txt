cmake_minimum_required(VERSION 3.16...3.30)

project(VanguardCLOB
    VERSION 0.1.0
    DESCRIPTION "Deterministic Central Limit Order Book"
    LANGUAGES CXX
)

# 1. Global C++20 & IDE Support
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 2. Toggleable AddressSanitizer Option
option(ENABLE_ASAN "Enable AddressSanitizer for memory leak and bounds checking" ON)

# 3. Core Engine Library (Decoupled from main.cpp so tests can link it)
add_library(lob_core
    src/OrderBook.cpp
    src/Parser.cpp
    src/Reporter.cpp
)

target_include_directories(lob_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Strict compiler warnings scoped ONLY to our code (not third-party dependencies)
if(MSVC)
    target_compile_options(lob_core PRIVATE /W4 /WX)
else()
    target_compile_options(lob_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

if(ENABLE_ASAN AND NOT MSVC)
    target_compile_options(lob_core PUBLIC -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(lob_core PUBLIC -fsanitize=address)
endif()

# 4. Main CLI Executable
add_executable(${PROJECT_NAME}
    src/main.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE lob_core)

# 5. GoogleTest Integration via FetchContent
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)

add_executable(lob_tests
    tests/test_matching.cpp
    tests/test_modifications.cpp
    tests/test_edge_cases.cpp
)

target_link_libraries(lob_tests PRIVATE
    lob_core
    GTest::gtest_main
)

gtest_discover_tests(lob_tests)