#ifndef TARGET_TRACKER_H
#define TARGET_TRACKER_H

#include "radar_measurement.h"

class TargetTracker
{
public:
    TargetTracker(
        double alpha,
        double beta
    );

    void processMeasurement(const RadarMeasurement &measurement);

    bool isInitialized() const;

    double getEstimatedX() const;
    double getEstimatedY() const;
    double getEstimatedVelocityX() const;
    double getEstimatedVelocityY() const;
    
   

private:
    bool initialized_ = false;
    bool velocityInitialized_ = false;

    double alpha_;
    double beta_;
    
    double estimatedX_ = 0.0;
    double estimatedY_ = 0.0;

    double estimatedVelocityX_ = 0.0;
    double estimatedVelocityY_ = 0.0;

    double previousTimestampSeconds_ = 0.0;
};

#endif