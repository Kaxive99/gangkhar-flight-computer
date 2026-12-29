cmake_minimum_required(VERSION 3.20)
project(gangkhar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# PID controller simulation
add_executable(pid_sim sim/pid_sim.cpp)
target_include_directories(pid_sim PRIVATE lib/control)

# IMU filter simulation
add_executable(imu_sim sim/imu_sim.cpp)
target_include_directories(imu_sim PRIVATE lib/imu)

# Flight simulation
add_executable(flight_sim sim/flight_sim.cpp)
target_include_directories(flight_sim PRIVATE lib/control)

# Barometer simulation
add_executable(barometer_sim sim/barometer_sim.cpp
        lib/barometer/barometer.h)
target_include_directories(barometer_sim PRIVATE lib/barometer)