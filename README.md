# Radar Tracking and Simulation System

A modern C++ simulation and tracking system that models moving targets,
generates radar sensor measurements, and estimates target motion from noisy
data.

## Project Status

Version 0.1 currently supports:

- A two-dimensional target model
- Position and velocity state
- Fixed-step movement simulation
- CMake-based builds

## Planned Features

- Radar measurement simulation
- Configurable measurement noise
- Alpha-beta tracking filter
- Kalman filtering
- Multiple-target tracking
- Track association
- Dropped measurement handling
- UDP communication
- Multithreaded processing
- Automated testing with GoogleTest
- Performance and accuracy analysis
- Visualization

## Technologies

- C++20
- CMake
- GoogleTest
- Linux
- UDP networking
- GitHub Actions


## Testing

Build the project and run all automated tests:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure

## Build

```bash
cmake -S . -B build
cmake --build build