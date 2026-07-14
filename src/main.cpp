#include "radar_sensor.h"
#include "target.h"
#include "target_tracker.h"

#include <cmath>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

int main()
{
    Target target(
        1,    // id
        0.0,  // positionX
        0.0,  // positionY
        10.0, // velocityX
        5.0   // velocityY
    );

    RadarSensor radarSensor(
        3.0, // positionNoiseStandardDeviation
        42   // randomSeed
    );

    TargetTracker tracker;

    constexpr double updateIntervalSeconds = 1.0;
    constexpr int simulationSteps = 10;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Starting radar target simulation\n\n";

    double radarSquaredErrorTotal = 0.0;
    double trackerSquaredErrorTotal = 0.0;

    for (int step = 0; step < simulationSteps; ++step)
    {
        const double currentTimeSeconds =
            step * updateIntervalSeconds;

        RadarMeasurement measurement =
            radarSensor.measure(target, currentTimeSeconds);

        tracker.processMeasurement(measurement);

        const double radarErrorX =
            measurement.measuredX - target.getX();

        const double radarErrorY =
            measurement.measuredY - target.getY();

        const double trackerErrorX =
            tracker.getEstimatedX() - target.getX();

        const double trackerErrorY =
            tracker.getEstimatedY() - target.getY();

        const double radarPositionError =
            std::sqrt(
                radarErrorX * radarErrorX +
                radarErrorY * radarErrorY);

        const double trackerPositionError =
            std::sqrt(
                trackerErrorX * trackerErrorX +
                trackerErrorY * trackerErrorY);

        radarSquaredErrorTotal += radarPositionError * radarPositionError;
        trackerSquaredErrorTotal += trackerPositionError * trackerPositionError;

        std::cout
            << "Time: " << currentTimeSeconds
            << " | Target: " << target.getId()
            << " | True: ("
            << target.getX() << ", "
            << target.getY() << ")"
            << " | Radar: ("
            << measurement.measuredX << ", "
            << measurement.measuredY << ")"
            << " | Estimated: ("
            << tracker.getEstimatedX() << ", "
            << tracker.getEstimatedY() << ")"
            << " | Estimated velocity: ("
            << tracker.getEstimatedVelocityX() << ", "
            << tracker.getEstimatedVelocityY() << ", "
            << " | Radar error: " << radarPositionError << " | Tracker error: " << trackerPositionError << '\n';

        target.update(updateIntervalSeconds);

        std::this_thread::sleep_for(
            std::chrono::seconds(1));
    }

    return 0;
}