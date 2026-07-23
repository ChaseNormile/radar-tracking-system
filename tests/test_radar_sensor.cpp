#include <gtest/gtest.h>

#include "radar_sensor.h"
#include "target.h"

#include <stdexcept>

TEST(RadarSensorTest, ZeroNoiseReturnsTruePosition)
{
    Target target(1, 100.0, 50.0, 10.0, 5.0);
    RadarSensor sensor(0.0, 42);

    const RadarMeasurement measurement =
        sensor.measure(target, 2.0);

    EXPECT_DOUBLE_EQ(measurement.measuredX, 100.0);
    EXPECT_DOUBLE_EQ(measurement.measuredY, 50.0);
    EXPECT_DOUBLE_EQ(measurement.timestampSeconds, 2.0);
    EXPECT_EQ(measurement.targetId, 1);
}

TEST(RadarSensorTest, RejectsNegativeNoiseDeviation)
{
    EXPECT_THROW(
        RadarSensor(-1.0, 42),
        std::invalid_argument
    );
}