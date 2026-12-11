cmake_minimum_required(VERSION 3.14)
project(banking_app)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(bank_app src/main.cpp src/account.cpp)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

add_executable(test_bank tests/test_bank.cpp src/account.cpp)

target_include_directories(test_bank PRIVATE src)
target_link_libraries(test_bank PRIVATE GTest::gtest_main)

enable_testing()

include(GoogleTest)
gtest_discover_tests(test_bank)