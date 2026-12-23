cmake_minimum_required(VERSION 3.20)
project(GamePortfolio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sim_server
    src/core/main.cpp
    src/sim/world.cpp
)

target_include_directories(sim_server PRIVATE
    src
)
