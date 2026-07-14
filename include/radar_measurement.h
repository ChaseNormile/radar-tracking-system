#ifndef RADAR_MEASUREMENT_H
#define RADAR_MEASUREMENT_H

struct RadarMeasurement
{
    int targetId;
    double measuredX;
    double measuredY;
    double timestampSeconds;
};

#endif