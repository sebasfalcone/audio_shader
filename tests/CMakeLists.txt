cmake_minimum_required(VERSION 3.20)

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
    tests
    queue_test.cpp
)

target_include_directories(
    tests
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/include/utils
)

target_link_libraries(
    tests
    PRIVATE
        GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(tests)

# Execute tests automatically after build
add_custom_command(TARGET tests
                   POST_BUILD
                   COMMAND ctest --output-on-failure)
