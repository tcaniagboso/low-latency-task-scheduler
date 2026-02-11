cmake_minimum_required(VERSION 3.16)

project(low_latency_scheduler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(scheduler
        src/main.cpp
        src/scheduler.cpp
        src/producer.cpp
)

find_package(Threads REQUIRED)

target_link_libraries(scheduler PRIVATE Threads::Threads)

target_include_directories(scheduler PRIVATE include)
