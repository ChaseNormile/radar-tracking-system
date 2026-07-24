#include "tracker_manager.h"

/* tracker_manager is responsible for managing multiple target trackers. It receives noisy radar measurements and updates the corresponding trackers. */

TrackerManager::TrackerManager(
    double alpha,
    double beta)
    : alpha_(alpha),
      beta_(beta)
{
}

void TrackerManager::processRadarMeasurement(
    const RadarMeasurement &measurement)
{
    auto [iterator, wasInserted] =
        trackers_.try_emplace( // If the target tracker does not exist, create a new one
            measurement.targetId,
            alpha_,
            beta_);

    iterator->second.processMeasurement(measurement); // Update the target tracker with the new measurement
}

const TargetTracker *TrackerManager::getTracker(
    int targetId) const

{
    const auto iterator = trackers_.find(targetId); 

    if (iterator == trackers_.end())
    {
        return nullptr;
    }

    return &(iterator->second); // Return a pointer to the target tracker for the specified target ID
}

bool TrackerManager::hasTracker(int targetId) const
{
    return trackers_.find(targetId) != trackers_.end(); // Check if a target tracker exists for a target ID
}

std::size_t TrackerManager::getTrackerCount() const
{
    return trackers_.size(); // Return the number of target trackers managed by the tracker manager
}