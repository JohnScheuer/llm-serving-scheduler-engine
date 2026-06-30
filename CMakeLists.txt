cmake_minimum_required(VERSION 3.16)
project(SchedulerEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(scheduler_engine
    src/main.cpp
    src/core/event_scheduler.cpp
    src/simulation/poisson_generator.cpp
)

target_include_directories(scheduler_engine PRIVATE
    src
)