#include "radar_sensor.h"
#include "tracker_manager.h"
#include <cmath>
#include <iostream>
#include <vector>
#include <stdexcept>

struct Errors
{
    double raw = 0, filtered = 0;
    int count = 0;
    void add(double a, double b)
    {
        raw += a * a;
        filtered += b * b;
        ++count;
    }
};

int main()
{
    Errors first, later, total;
    for (unsigned seed = 0; seed < 100; ++seed)
    {
        RadarSensor sensor(3.0, seed);
        TrackerManager manager(0.8, 0.2);
        std::vector<Target> targets{{1, 0, 0, 10, 5}, {2, 100, 50, -5, 2}};
        for (int i = 0; i < 100; ++i)
        {
            for (auto &t : targets)
            {
                auto m = sensor.measure(t, i * 5.0);
                manager.processRadarMeasurement(m);
                auto p = manager.getTracker(m.targetId);
                if (!p)
                    throw std::runtime_error("Missing track");
                double a = std::hypot(m.measuredX - t.getX(), m.measuredY - t.getY());
                double b = std::hypot(p->getEstimatedX() - t.getX(), p->getEstimatedY() - t.getY());
                (i < 10 ? first : later).add(a, b);
                total.add(a, b);
                t.update(5.0);
            }
        }
    }
    std::cout << "samples,raw_rmse,tracker_rmse\n";
    for (auto e : {first, later, total})
        std::cout << e.count << ',' << std::sqrt(e.raw / e.count)
                  << ',' << std::sqrt(e.filtered / e.count) << '\n';

    constexpr double maxStartupRMSE = 4.0;
    constexpr double maxSteadyStateRMSE = 3.70;
    constexpr double maxOverallRMSE = 3.75;

    const double startupRMSE =
        std::sqrt(first.filtered / first.count);

    const double steadyStateRMSE =
        std::sqrt(later.filtered / later.count);

    const double overallRMSE =
        std::sqrt(total.filtered / total.count);

    bool passed = true;

    auto checkAccuracy = [&](const char *name,
                             double actual,
                             double maximum)
    {
        if (!std::isfinite(actual) || actual > maximum)
        {
            std::cerr << "FAILED: " << name
                      << " RMSE = " << actual
                      << " (maximum: " << maximum << ")\n";

            passed = false;
        }
        else
        {
            std::cout << "PASSED: " << name
                      << " RMSE = " << actual
                      << " (maximum: " << maximum << ")\n";
        }
    };

    checkAccuracy("Startup", startupRMSE, maxStartupRMSE);
    checkAccuracy("Steady-state", steadyStateRMSE, maxSteadyStateRMSE);
    checkAccuracy("Overall", overallRMSE, maxOverallRMSE);

    return passed ? 0 : 1;
}
