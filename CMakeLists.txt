cmake_minimum_required(VERSION 3.20)
project(threads_demo CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(fizzbuzz-demo
    src/main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Renderer.cpp
)

target_link_libraries(fizzbuzz-demo PRIVATE Threads::Threads)

if (MSVC)
  target_compile_options(fizzbuzz-demo PRIVATE /W4 /permissive-)
else()
  target_compile_options(fizzbuzz-demo PRIVATE -Wall -Wextra -Wpedantic)
endif()
