#include <gtest/gtest.h>
#include "tracker_manager.h"
#include "target_tracker.h"
#include <stdexcept>

TEST(TrackerManagerTest, CreatesNewTrackerOnFirstMeasurement)
{
    TrackerManager manager(0.85, 0.20); // alpha, beta

    RadarMeasurement measurement{1, 10.0, 20.0, 0.0};

    manager.processRadarMeasurement(measurement);

    EXPECT_TRUE(manager.hasTracker(1));
    const TargetTracker* tracker = manager.getTracker(1);
    EXPECT_EQ(manager.getTrackerCount(), 1);
    ASSERT_NE(tracker, nullptr);
    ASSERT_EQ(manager.getTracker(999), nullptr);
    EXPECT_TRUE(tracker->isInitialized());
    EXPECT_DOUBLE_EQ(tracker->getEstimatedX(), 10.0);
    EXPECT_DOUBLE_EQ(tracker->getEstimatedY(), 20.0);
}
