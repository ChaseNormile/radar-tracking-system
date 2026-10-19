# Radar Tracking and Simulation System

A C++20 console application that simulates moving targets in two dimensions, generates noisy radar-like position measurements, and estimates target position and velocity using an **alpha-beta tracking filter**. The simulator compares raw measurements with filtered estimates using root-mean-square error (RMSE).

**Focus:** C++ systems programming, object-oriented design, simulation, state estimation, automated testing, and reproducible experiments.

## Implemented Features

- **2D target simulation:** Models multiple targets with unique IDs, positions, and constant velocities.
- **Simulated radar sensor:** Adds independently generated, zero-mean Gaussian noise to measured X and Y positions; supports a configurable noise standard deviation and random seed.
- **Alpha-beta tracker:** Predicts each target's next position and corrects position and velocity estimates using timestamped measurements.
- **Multi-target management:** Creates and updates one `TargetTracker` per known target ID using `std::unordered_map`.
- **Accuracy evaluation:** Computes per-target and overall RMSE for raw radar measurements and tracking estimates, plus a percentage difference.
- **Input validation:** Rejects negative sensor-noise standard deviation, alpha/beta values outside `[0, 1]`, and non-increasing timestamps within a track.
- **Automated tests:** Uses GoogleTest with CTest integration for key sensor, tracker, and tracker-manager behavior.

> This is a software simulation, not an interface to physical radar equipment. Target IDs are provided with each measurement; automatic association of unknown measurements to tracks is not implemented.

## How It Works

1. A `Target` moves according to a constant-velocity model.
2. `RadarSensor` samples a noisy X/Y position measurement for the target.
3. `TrackerManager` routes the timestamped measurement to the corresponding `TargetTracker` by target ID.
4. The tracker predicts position from its previous state, then applies alpha-beta corrections using the measurement residual.
5. The simulator prints true positions, noisy measurements, estimated positions and velocities, and error statistics.

The filter uses the same predict-and-correct operation independently for the X and Y axes:

```text
predicted_position = previous_estimated_position + estimated_velocity * dt
residual           = measured_position - predicted_position
estimated_position = predicted_position + alpha * residual
estimated_velocity = estimated_velocity + (beta / dt) * residual
```

The first measurement initializes a track's position; velocity starts at zero. Subsequent measurements must have increasing timestamps.

## Demo Configuration

The scenario currently defined in `src/main.cpp` uses:

| Setting | Value |
| --- | --- |
| Simulated targets | 2 |
| Simulation steps | 10 |
| Simulated time between steps | 5 seconds |
| Noise standard deviation | 3.0 per position axis |
| Random seed | 41 |
| Alpha / beta | 0.80 / 0.20 |

The program pauses for one real second between steps for readability; this is separate from its five-second **simulated** time interval. These parameters are set in source code rather than through command-line options.

## Project Structure

```text
include/                  Public headers for target, radar sensor, measurements, and tracking
src/                      Simulation executable and implementation of the radar library
tests/                    GoogleTest test sources
CMakeLists.txt            CMake targets and CTest/GoogleTest setup
```

Core components:

| Component | Responsibility |
| --- | --- |
| `Target` | Maintains ground-truth position and velocity |
| `RadarSensor` | Produces timestamped noisy position measurements |
| `TargetTracker` | Estimates position and velocity with an alpha-beta filter |
| `TrackerManager` | Maps target IDs to independent trackers |
| `radar_simulator` | Runs the scenario and reports errors and RMSE |

## Build and Run

**Requirements:** A C++20-capable compiler and CMake 3.20 or newer. The first configuration downloads GoogleTest using CMake `FetchContent`, so internet access is required.

From the repository root on Linux or WSL:

```bash
cmake -S . -B build
cmake --build build
./build/radar_simulator
```

On multi-configuration generators (such as some Windows setups), the executable may be inside a configuration-specific folder such as `build/Debug/`.

## Run Tests

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Existing GoogleTest cases cover zero-noise sensor measurements, rejection of negative noise settings, initialization from a first measurement, rejection of non-increasing timestamps, and creation/retrieval of a tracker for a new target ID. Additional test coverage is a future improvement.

## Interpreting Results

For each target, the simulator measures the Euclidean distance between its true position and either the noisy radar measurement or the filtered tracking estimate. It then calculates:

```text
RMSE = sqrt(sum(position_error^2) / number_of_measurements)
percentage_difference = (radar_RMSE - tracker_RMSE) / radar_RMSE * 100
```

A positive percentage difference means the filter had lower RMSE in that run; a negative one means the filter performed worse. Results depend on the scenario and filter parameters, and no improvement is guaranteed.

## Potential Improvements (Not Yet Implemented)

- Implement a Kalman filter for more flexible motion and uncertainty models.
- Associate measurements to tracks when target IDs are not supplied.
- Handle missed/dropped measurements and more complex target motion.
- Add UDP input, actual concurrent processing, and visualization.
- Expand test coverage and add CI automation with GitHub Actions.

## Technologies

**C++20 · CMake · GoogleTest · CTest · Linux/WSL**

Developed as a personal systems-programming and simulation project.
