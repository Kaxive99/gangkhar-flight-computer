cmake_minimum_required(VERSION 3.20)
project(gangkhar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sim sim/main.cpp
        lib/imu/complementary_filter.h
        lib/control/proportional_controller.h)
target_include_directories(sim PRIVATE lib/imu)
