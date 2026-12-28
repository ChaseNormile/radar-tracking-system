#include "target_tracker.h"
#include <stdexcept>
/* target_tracker is responsible for tracking one target. It receives noisy radar measurements over time and estimates that
targets position and velocity.*/
TargetTracker::TargetTracker(
    double alpha,
    double beta)
    : alpha_(alpha),
      beta_(beta)
{
    if (alpha < 0.0 || alpha > 1.0)
    {
        throw std::invalid_argument(
            "Alpha must be in the range [0, 1]");
    }

    if (beta < 0.0 || beta > 1.0)
    {
        throw std::invalid_argument(
            "Beta must be in the range [0, 1]");
    }
}

void TargetTracker::processMeasurement(const RadarMeasurement &measurement)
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

    if (!velocityInitialized_)
    {
        estimatedVelocityX_ = (measurement.measuredX - estimatedX_) / deltaTime;
        estimatedVelocityY_ = (measurement.measuredY - estimatedY_) / deltaTime;
        estimatedX_ = measurement.measuredX;
        estimatedY_ = measurement.measuredY;
        previousTimestampSeconds_ = measurement.timestampSeconds;
        
        velocityInitialized_ = true;
        return;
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