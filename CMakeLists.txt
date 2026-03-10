cmake_minimum_required(VERSION 3.16)
project(cpp_systems_playground LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(cpp_systems
    src/task_queue.cpp
)

target_include_directories(cpp_systems PUBLIC include)

target_compile_options(cpp_systems PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

# Optional sanitizers
set(SANITIZE "" CACHE STRING "Enable sanitizer: address|thread|undefined")

if (SANITIZE STREQUAL "address")
    target_compile_options(cpp_systems PRIVATE -fsanitize=address -fno-omit-frame-pointer)
    target_link_options(cpp_systems PRIVATE -fsanitize=address)
elseif (SANITIZE STREQUAL "thread")
    target_compile_options(cpp_systems PRIVATE -fsanitize=thread -fno-omit-frame-pointer)
    target_link_options(cpp_systems PRIVATE -fsanitize=thread)
elseif (SANITIZE STREQUAL "undefined")
    target_compile_options(cpp_systems PRIVATE -fsanitize=undefined -fno-omit-frame-pointer)
    target_link_options(cpp_systems PRIVATE -fsanitize=undefined)
endif()

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests
    tests/task_queue_test.cpp
)

target_link_libraries(tests PRIVATE
    cpp_systems
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(tests)