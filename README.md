# Gangkhar Flight Computer

Flight computer logic for a model rocket, written in C++17.

**Status:** the PC simulation works. The ESP32 port is next; nothing runs on hardware yet.

![Altitude chart](docs/gangkhar_flight_chart.png)

## Results (simulation)

- Flight with a D12-3 motor, air drag and parachute: apogee about 102 m
- Launch, descent and landing are detected from noisy barometer data
- Angle error after 10 s: about 1 degree with the complementary filter, about 20 degrees with the gyroscope alone

## Modules

- [x] Flight state machine: Idle, Climb, Descent, Landed
- [x] Barometer: pressure to altitude and back
- [x] Complementary filter for IMU data
- [x] PID controller with anti-windup
- [x] Speed smoothing
- [ ] Unit tests
- [ ] ESP32 hardware integration

## Structure

- `lib/`: platform-independent logic, meant to be reused on the ESP32
- `sim/`: PC simulations and the plotting script

## Build and run

You need CMake 3.20+ and a C++17 compiler.

    cmake -S . -B cmake-build-debug
    cmake --build cmake-build-debug
    cd cmake-build-debug
    ./flight_sim

Other programs: `imu_sim`, `pid_sim`, `barometer_sim`.

## Plot the flight

`flight_sim` saves `flight.csv`. Then, from the main project folder (needs matplotlib):

    python3 sim/plot_flight.py