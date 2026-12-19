cmake_minimum_required(VERSION 3.20)

project(CppThreadPool VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

add_executable(thread_pool_demo
    examples/main.cpp
    src/ThreadPool.cpp
)

target_include_directories(thread_pool_demo PRIVATE include)

target_link_libraries(thread_pool_demo PRIVATE Threads::Threads)