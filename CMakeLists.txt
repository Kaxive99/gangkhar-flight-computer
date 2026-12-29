cmake_minimum_required(VERSION 3.20)
project(gangkhar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(pid_sim sim/pid_sim.cpp)
target_include_directories(pid_sim PRIVATE lib/imu lib/control)



add_executable(imu_sim sim/imu_sim.cpp)
target_include_directories(imu_sim PRIVATE lib/imu)
add_executable(flight_sim sim/flight_sim.cpp
        lib/control/flight/flight_state_machine.h
        lib/filters/smoother.h)
target_include_directories(flight_sim PRIVATE lib/control)


