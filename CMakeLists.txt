cmake_minimum_required(VERSION 3.16)
project(cpp_systems_playground LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(playground src/main.cpp)

target_compile_options(playground PRIVATE -Wall -Wextra -Wpedantic)

target_include_directories(playground PRIVATE include)

# Optional: enable via -DSANITIZE=address|thread|undefined
set(SANITIZE "" CACHE STRING "Enable sanitizer: address|thread|undefined")
if (SANITIZE STREQUAL "address")
  target_compile_options(playground PRIVATE -fsanitize=address -fno-omit-frame-pointer)
  target_link_options(playground PRIVATE -fsanitize=address)
elseif (SANITIZE STREQUAL "thread")
  target_compile_options(playground PRIVATE -fsanitize=thread -fno-omit-frame-pointer)
  target_link_options(playground PRIVATE -fsanitize=thread)
elseif (SANITIZE STREQUAL "undefined")
  target_compile_options(playground PRIVATE -fsanitize=undefined -fno-omit-frame-pointer)
  target_link_options(playground PRIVATE -fsanitize=undefined)
endif()
