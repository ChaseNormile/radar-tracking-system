#include "target.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <thread>

int main()
{
    Target target(
        1,
        0.0,
        0.0,
        10.0,
        5.0
    );

    constexpr double updateIntervalSeconds = 1.0;
    constexpr int simulationSteps = 10;

    std::cout << "Starting radar target simulation\n\n";

    for (int step = 0; step < simulationSteps; ++step)
    {
        std::cout
            << "Time: " << step << " seconds"
            << " | Target: " << target.getId()
            << " | Position: ("
            << std::fixed << std::setprecision(2)
            << target.getX() << ", "
            << target.getY() << ")\n";

        target.update(updateIntervalSeconds);

        std::this_thread::sleep_for(
            std::chrono::seconds(1)
        );
    }

    return 0;
}