#include "radar_sensor.h"
#include "target.h"
#include "target_tracker.h"
#include "tracker_manager.h"

#include <cmath>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>
#include <vector>
#include <unordered_map>
#include <cstddef>

struct ErrorTotals{
    double radarSquaredError = 0.0;
    double trackerSquaredError = 0.0;
    std::size_t sampleCount = 0;
};

int main()
{   

    std::vector<Target> targets{
        Target(
            1,    // id
            0.0,  // positionX
            0.0,  // positionY
            10.0, // velocityX
            5.0   // velocityY
        ),
        Target(
            2,    // id
            100.0,  // positionX
            50.0,  // positionY
            -5.0, // velocityX
            2.0   // velocityY
        )   
    };

    RadarSensor radarSensor(
        3.0, // positionNoiseStandardDeviation
        41   // randomSeed
    );

    TrackerManager trackerManager(
        0.80, // alpha
        0.20  // beta
    );


    std::unordered_map<int, ErrorTotals> errorTotals;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Starting mulitple target radar simulation\n\n";


        constexpr double updateIntervalSeconds = 5.0; 
        constexpr int simulationSteps = 10;


    for (int step = 0; step < simulationSteps; ++step)
    {
        const double currentTimeSeconds =
            step * updateIntervalSeconds;
        std::cout << "========================================\n";
        std::cout << "Time: " << currentTimeSeconds << " seconds\n";
        std::cout << "========================================\n";

        for (const Target& target : targets)
        {
            const RadarMeasurement measurement =
                radarSensor.measure(
                    target,
                    currentTimeSeconds
                );

            trackerManager.processRadarMeasurement(
                measurement
            );

            const TargetTracker* tracker =
                trackerManager.getTracker(
                    measurement.targetId
                );

            if (tracker == nullptr)
            {
                std::cerr
                    << "Unable to retrieve tracker for target "
                    << measurement.targetId
                    << '\n';

                return 1;
            }

            const double radarErrorX =
                measurement.measuredX - target.getX();

            const double radarErrorY =
                measurement.measuredY - target.getY();

            const double trackerErrorX =
                tracker->getEstimatedX() - target.getX();

            const double trackerErrorY =
                tracker->getEstimatedY() - target.getY();

            const double radarPositionError =
                std::sqrt(
                    radarErrorX * radarErrorX +
                    radarErrorY * radarErrorY
                );

            const double trackerPositionError =
                std::sqrt(
                    trackerErrorX * trackerErrorX +
                    trackerErrorY * trackerErrorY
                );

            ErrorTotals& totals =
                errorTotals[target.getId()];

            totals.radarSquaredError +=
                radarPositionError * radarPositionError;

            totals.trackerSquaredError +=
                trackerPositionError * trackerPositionError;

            ++totals.sampleCount;

            std::cout
                << "Target " << target.getId() << '\n'

                << "  True:      ("
                << target.getX()
                << ", "
                << std::setw(3) << target.getY()
                << ")\n"

                << "  Radar:     ("
                << measurement.measuredX
                << ", "
                << std::setw(3) << measurement.measuredY
                << ")\n"

                << "  Estimated: ("
                << tracker->getEstimatedX()
                << ", "
                << std::setw(3) << tracker->getEstimatedY()
                << ")\n"

                << "  Velocity:  ("
                << tracker->getEstimatedVelocityX()
                << ", "
                << std::setw(3)
                << tracker->getEstimatedVelocityY()
                << ")\n"

                << "  Radar error:   "
                << std::setw(7) << radarPositionError
                << '\n'

                << "  Tracker error: "
                << std::setw(7) << trackerPositionError
                << "\n\n";
        }

        // Move every target after all measurements
        // for the current time step are complete.
        for (Target& target : targets)
        {
            target.update(updateIntervalSeconds);
        }

        // One delay per simulation step, not per target.
        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    std::cout
        << "========================================\n"
        << "           Simulation Results\n"
        << "========================================\n"
        << "Active trackers: "
        << trackerManager.getTrackerCount()
        << "\n\n";

    double overallRadarSquaredError = 0.0;
    double overallTrackerSquaredError = 0.0;
    std::size_t overallSampleCount = 0;

    for (const Target& target : targets)
    {
        const ErrorTotals& totals =
            errorTotals.at(target.getId());

        const double radarRmse =
            std::sqrt(
                totals.radarSquaredError /
                totals.sampleCount
            );

        const double trackerRmse =
            std::sqrt(
                totals.trackerSquaredError /
                totals.sampleCount
            );

        double improvementPercent = 0.0;

        if (radarRmse > 0.0)
        {
            improvementPercent =
                ((radarRmse - trackerRmse) /
                 radarRmse) *
                100.0;
        }

        std::cout
            << "Target " << target.getId() << '\n'
            << "  Radar RMSE:   "
            << radarRmse << '\n'
            << "  Tracker RMSE: "
            << trackerRmse << '\n'
            << "  Improvement:  "
            << improvementPercent << "%\n\n";

        overallRadarSquaredError +=
            totals.radarSquaredError;

        overallTrackerSquaredError +=
            totals.trackerSquaredError;

        overallSampleCount +=
            totals.sampleCount;
    }

    const double overallRadarRmse =
        std::sqrt(
            overallRadarSquaredError /
            overallSampleCount
        );

    const double overallTrackerRmse =
        std::sqrt(
            overallTrackerSquaredError /
            overallSampleCount
        );

    double overallImprovementPercent = 0.0;

    if (overallRadarRmse > 0.0)
    {
        overallImprovementPercent =
            ((overallRadarRmse -
              overallTrackerRmse) /
             overallRadarRmse) *
            100.0;
    }

    std::cout
        << "Overall results\n"
        << "  Radar RMSE:   "
        << overallRadarRmse << '\n'
        << "  Tracker RMSE: "
        << overallTrackerRmse << '\n'
        << "  Improvement:  "
        << overallImprovementPercent << "%\n"
        << "========================================\n";

    return 0;
}