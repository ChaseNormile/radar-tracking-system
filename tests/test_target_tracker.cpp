
#include <gtest/gtest.h>

#include "target_tracker.h"
#include "target.h"

#include <stdexcept>

TEST(TargetTrackerTest, InitializesFromFirstMeasurement)
{
    TargetTracker tracker(0.85, 0.20); // alpha, beta

    tracker.processMeasurement(
        RadarMeasurement{1, 10.0, 20.0, 0.0}
    );

    EXPECT_TRUE(tracker.isInitialized());
    EXPECT_DOUBLE_EQ(tracker.getEstimatedX(), 10.0);
    EXPECT_DOUBLE_EQ(tracker.getEstimatedY(), 20.0);
    EXPECT_DOUBLE_EQ(
        tracker.getEstimatedVelocityX(),
        0.0
    );
}

TEST(TargetTrackerTest, RejectsNonIncreasingTimestamp)
{
    TargetTracker tracker(0.85, 0.20); // alpha, beta

    tracker.processMeasurement(
        RadarMeasurement{1, 10.0, 20.0, 1.0}
    );

    EXPECT_THROW(
        tracker.processMeasurement(
            RadarMeasurement{1, 15.0, 25.0, 1.0}
        ),
        std::invalid_argument
    );
}


TEST(TargetTrackerTest, InitializesVelocityFromSecondMeasurement)
{
    TargetTracker tracker(0.80, 0.20);

    tracker.processMeasurement(
        RadarMeasurement{1, 10.0, 20.0, 0.0}
    );

    tracker.processMeasurement(
        RadarMeasurement{1, 60.0, -5.0, 5.0}
    );

    EXPECT_DOUBLE_EQ(tracker.getEstimatedVelocityX(), 10.0);
    EXPECT_DOUBLE_EQ(tracker.getEstimatedVelocityY(), -5.0);

    EXPECT_DOUBLE_EQ(tracker.getEstimatedX(), 60.0);
    EXPECT_DOUBLE_EQ(tracker.getEstimatedY(), -5.0);
}