#include "radar_sensor.h"

#include <stdexcept>

RadarSensor::RadarSensor(
    double positionNoiseStandardDeviation,
    unsigned int randomSeed)
    : randomGenerator_(randomSeed),
      positionNoiseDistribution_(
          0.0,
          positionNoiseStandardDeviation)
{
    if (positionNoiseStandardDeviation < 0.0)
    {
        throw std::invalid_argument(
            "Position noise standard deviation cannot be negative");
    }
}

RadarMeasurement RadarSensor::measure(
    const Target &target,
    double timestampSeconds)
{
    return RadarMeasurement{
        target.getId(),
        target.getX() +
            positionNoiseDistribution_(randomGenerator_),
        target.getY() +
            positionNoiseDistribution_(randomGenerator_),
        timestampSeconds};
}

