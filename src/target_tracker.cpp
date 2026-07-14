#include "target_tracker.h"
#include <stdexcept>

void TargetTracker::processMeasurement(
    const RadarMeasurement &measurement)
{
    if (!initialized_)
    {
        estimatedX_ = measurement.measuredX;
        estimatedY_ = measurement.measuredY;
        previousTimestampSeconds_ =
            measurement.timestampSeconds;

        estimatedVelocityX_ = 0.0;
        estimatedVelocityY_ = 0.0;

        previousTimestampSeconds_ = measurement.timestampSeconds;

        initialized_ = true;
        return;
    }

    const double deltaTime =
        measurement.timestampSeconds -
        previousTimestampSeconds_;

    if (deltaTime <= 0.0)
    {
        throw std::invalid_argument(
            "Timestamp must be greater than the previous timestamp");
    }

    const double predictedX = estimatedX_ + estimatedVelocityX_ * deltaTime;

    const double predictedY = estimatedY_ + estimatedVelocityY_ * deltaTime;

    const double residualX = measurement.measuredX - predictedX;

    const double residualY = measurement.measuredY - predictedY;

    estimatedX_ = predictedX + alpha_ * residualX;

    estimatedY_ = predictedY + alpha_ * residualY;

    estimatedVelocityX_ += (beta_ / deltaTime) * residualX;

    estimatedVelocityY_ += (beta_ / deltaTime) * residualY;

    previousTimestampSeconds_ = measurement.timestampSeconds;
}

bool TargetTracker::isInitialized() const
{
    return initialized_;
}

double TargetTracker::getEstimatedX() const
{
    return estimatedX_;
}

double TargetTracker::getEstimatedY() const
{
    return estimatedY_;
}

double TargetTracker::getEstimatedVelocityX() const
{
    return estimatedVelocityX_;
}

double TargetTracker::getEstimatedVelocityY() const
{
    return estimatedVelocityY_;
}