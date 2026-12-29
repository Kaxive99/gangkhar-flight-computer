# Gangkhar Flight Computer

Modular ESP32 flight computer written in C++. Logic is developed and tested in a PC simulation first, then moved to hardware.

## Modules
- [x] IMU: complementary filter (PC simulation)
- [x] PID controller with P, I and D terms (PC simulation)
- [x] Anti-windup
- [x] Barometer and altitude
- [ ] ESP32 hardware integration

## Structure
- `lib/`: platform-independent logic (reused on PC and ESP32)
- `sim/`: PC simulations

## Build
Open the folder in CLion (CMake project) and run a target, for example `imu_sim` or `pid_sim`.

## Flight simulation
Simulated flight with a D12-3 motor, air drag and parachute.

![Altitude chart](docs/gangkhar_flight_chart.png)