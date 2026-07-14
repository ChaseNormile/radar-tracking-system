#ifndef RADAR_SENSOR_H
#define RADAR_SENSOR_H

#include "radar_measurement.h"
#include "target.h"

#include <random>

class RadarSensor
{
public:
    RadarSensor(
        double positionNoiseStandardDeviation,
        unsigned int randomSeed);

    RadarMeasurement measure(
        const Target &target,
        double timestampSeconds);

private:
    std::mt19937 randomGenerator_;
    std::normal_distribution<double> positionNoiseDistribution_;
};

#endif