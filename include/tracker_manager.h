#ifndef TRACKER_MANAGER_H
#define TRACKER_MANAGER_H

#include "radar_measurement.h"
#include "target_tracker.h"

#include <cstddef>
#include <unordered_map>

class TrackerManager
{
public:
    TrackerManager( 
        double alpha,
        double beta
    );

    void processRadarMeasurement( //receives a radar measurement and updates the corresponding target tracker. If the target tracker does not exist, it creates a new one.
        const RadarMeasurement& measurement 
    );

    const TargetTracker* getTracker(int targetId) const; //returns a pointer to the target tracker for a specified target ID.

    bool hasTracker(int targetId) const; //checks if a target tracker exists for a target ID.

    std::size_t getTrackerCount() const; //returns number of target trackers managed by tracker manager

private:
    double alpha_;
    double beta_;

    std::unordered_map<int, TargetTracker> trackers_; //key = targetId, value = TargetTracker
};

#endif