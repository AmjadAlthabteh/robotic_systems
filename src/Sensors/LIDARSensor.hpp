#pragma once

#include <vector>
#include <random>

struct LIDARPoint {
    double angle;      // radians
    double distance;   // meters
    double intensity;  // 0-255
};

struct LIDARScan {
    std::vector<LIDARPoint> points;
    double scanTime;
    int totalPoints;
};

class LIDARSensor {
private:
    std::mt19937 rng;
    std::uniform_real_distribution<double> uniformDist;
    std::normal_distribution<double> noiseDist;

    int scanResolution;    // points per scan
    double maxRange;        // meters
    double minRange;        // meters
    double angularRange;    // radians (2*PI for 360°)
    double rangeNoise;      // meters

    LIDARScan currentScan;

public:
    LIDARSensor(int resolution = 360, double maxR = 30.0);

    void performScan(double robotX, double robotY, double robotHeading);
    LIDARScan getScan() const;

    void setResolution(int resolution);
    void setMaxRange(double range);
    void setNoiseLevel(double noise);

    std::vector<double> detectObstacles(double minDistance) const;

private:
    double simulateDistance(double angle, double x, double y, double heading);
    double addNoise(double value);
    bool rayHitsObstacle(double angle, double distance);
};
