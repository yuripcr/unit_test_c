cmake_minimum_required(VERSION 3.22)

project(handlecommands_tests)

add_library(commands_lib STATIC
    ${CMAKE_SOURCE_DIR}/app/handle_commands/inc/handle_commands.h
    ${CMAKE_SOURCE_DIR}/app/handle_commands/src/handle_commands.c
)

target_include_directories(commands_lib
    PUBLIC
        ${CMAKE_SOURCE_DIR}/app/handle_commands/inc/
)

add_executable(test_handlecommands
    main.cpp     
    test.cpp      
)


target_link_libraries(test_handlecommands
    PUBLIC
    commands_lib
    PUBLIC
    CppUTest::CppUTest CppUTest::CppUTestExt
)
enable_testing()

add_test(NAME HandleCommandsTests COMMAND test_handlecommands)