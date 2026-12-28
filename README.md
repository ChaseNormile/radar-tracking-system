# Radar Tracking & Simulation System

A C++20 multi-target radar simulation that estimates object positions
and velocities from noisy sensor measurements using an alpha-beta filter.

The system models sensor uncertainty, maintains independent target
tracks, and evaluates tracking accuracy against known ground truth.

## Key Results

Improved tracker initialization by estimating velocity from the first
two sensor measurements, reducing startup position RMSE by **39.2%**
and overall position RMSE by **8.5%** across 20,000 simulated measurements.

| Evaluation Period | Original RMSE | Improved RMSE | Reduction |
|---|---:|---:|---:|
| First 10 steps | 6.161 | 3.745 | 39.2% |
| Remaining 90 steps | 3.485 | 3.483 | 0.1% |
| Overall | 3.838 | 3.510 | 8.5% |

### Benchmark Configuration

- 100 random seeds
- 2 independently tracked targets
- 100 simulation steps per target
- 20,000 total measurements
- Gaussian measurement noise (σ = 3.0)
- Alpha = 0.80
- Beta = 0.20
- Measurement interval = 5 seconds

Results reflect the simulated constant-velocity scenarios described above.

## Features

- Two-dimensional multi-target simulation
- Gaussian sensor noise with reproducible random seeds
- Alpha-beta position and velocity estimation
- Two-measurement velocity initialization
- Independent target tracking using std::unordered_map
- Timestamp and parameter validation
- Automated unit and regression testing
- Reproducible accuracy benchmarking

## System Architecture

| Component | Responsibility |
|---|---|
| Target | Simulates ground-truth position and velocity |
| RadarSensor | Generates noisy position measurements |
| RadarMeasurement | Stores measurement data and timestamps |
| TargetTracker | Estimates position and velocity |
| TrackerManager | Maintains independent trackers by target ID |

## Technologies

- C++20
- CMake
- GoogleTest
- GCC
- Linux / WSL

## Building the Project

### Prerequisites

- C++20-compatible compiler
- CMake 3.20 or newer
- Git
- Internet access during initial configuration for GoogleTest

### Clone the repository

```bash
git clone https://github.com/ChaseNormile/radar-tracking-system.git
cd radar-tracking-system
```

### Configure and build

```bash
cmake -S . -B build
cmake --build build
```

### Run the simulation

```bash
./build/radar_simulator
```

### Run automated tests

```bash
ctest --test-dir build --output-on-failure
```

### Run the accuracy benchmark

```bash
./build/radar_benchmark
```

## Engineering Improvements

### Velocity Initialization

The original implementation initialized velocity to zero and relied
on subsequent alpha-beta corrections to estimate target motion.
This introduced significant tracking error during startup.