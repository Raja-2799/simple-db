cmake_minimum_required(VERSION 3.20)

project(SimpleDB)

set(CMAKE_CXX_STANDARD 20)

#
# Database library
#
add_library(simpledb_lib
    src/storage/blockId.cc
    src/common/byte_buffer.cc
    src/storage/page.cc
    src/storage/file_manager.cc
)

target_include_directories(simpledb_lib PUBLIC src)

#
# Main executable
#
add_executable(simpledb
    src/main.cc
)

target_link_libraries(simpledb
    simpledb_lib
)

#
# Tests
#
enable_testing()

find_package(GTest REQUIRED)

add_executable(simpledb_tests
    tests/storage/blockId_test.cc
    tests/common/byte_buffer_test.cc
    tests/storage/page_test.cc
    tests/storage/file_manager_test.cc
)

target_link_libraries(simpledb_tests
    simpledb_lib
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(simpledb_tests)