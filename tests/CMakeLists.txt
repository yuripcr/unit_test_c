cmake_minimum_required(VERSION 3.22)

include(CTest)

include(FetchContent)
FetchContent_Declare(
    CppUTest
    GIT_REPOSITORY https://github.com/cpputest/cpputest.git
    GIT_TAG master
    SOURCE_DIR "${CMAKE_SOURCE_DIR}/third-party/cpputest"
)
FetchContent_MakeAvailable(CppUTest)

enable_testing()

add_subdirectory(handle_commands)
