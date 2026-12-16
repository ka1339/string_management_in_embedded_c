cmake_minimum_required(VERSION 3.10.0)
project(string_management_in_embedded_c VERSION 0.1.0 LANGUAGES C)

add_library(embedded_string embedded_string.c)
target_include_directories(embedded_string PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_library(embedded_buffer embedded_buffer.c)
target_include_directories(embedded_buffer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(string_management_in_embedded_c main.c)
target_link_libraries(string_management_in_embedded_c PRIVATE embedded_string embedded_buffer)

include(CTest)
if(BUILD_TESTING)
    add_executable(embedded_string_tests embedded_string_tests.c)
    target_link_libraries(embedded_string_tests PRIVATE embedded_string)
    add_test(NAME embedded_string_tests COMMAND embedded_string_tests)

    add_executable(embedded_buffer_tests embedded_buffer_tests.c)
    target_link_libraries(embedded_buffer_tests PRIVATE embedded_buffer)
    add_test(NAME embedded_buffer_tests COMMAND embedded_buffer_tests)
endif()

