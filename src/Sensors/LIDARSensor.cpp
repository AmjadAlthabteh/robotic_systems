#include "LIDARSensor.hpp"
#include <chrono>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

LIDARSensor::LIDARSensor(int resolution, double maxR)
    : scanResolution(resolution), maxRange(maxR), minRange(0.1),
      angularRange(2 * M_PI), rangeNoise(0.02) {

    auto seed = std::chrono::system_clock::now().time_since_epoch().count();
    rng.seed(static_cast<unsigned int>(seed) + 2000);
    uniformDist = std::uniform_real_distribution<double>(0.0, 1.0);
    noiseDist = std::normal_distribution<double>(0.0, 1.0);

    currentScan.totalPoints = scanResolution;
}

void LIDARSensor::performScan(double robotX, double robotY, double robotHeading) {
    currentScan.points.clear();
    currentScan.scanTime = 0.1;  // 100ms scan time

    double angleStep = angularRange / scanResolution;

    for (int i = 0; i < scanResolution; ++i) {
        double angle = i * angleStep;
        double worldAngle = angle + robotHeading;

        double distance = simulateDistance(worldAngle, robotX, robotY, robotHeading);

        LIDARPoint point;
        point.angle = angle;
        point.distance = distance;
        point.intensity = (distance < maxRange) ? 200.0 + uniformDist(rng) * 55.0 : 0.0;

        currentScan.points.push_back(point);
    }

    currentScan.totalPoints = currentScan.points.size();
}

LIDARScan LIDARSensor::getScan() const {
    return currentScan;
}

void LIDARSensor::setResolution(int resolution) {
    scanResolution = resolution;
}

void LIDARSensor::setMaxRange(double range) {
    maxRange = range;
}

void LIDARSensor::setNoiseLevel(double noise) {
    rangeNoise = noise;
}

std::vector<double> LIDARSensor::detectObstacles(double minDistance) const {
    std::vector<double> obstacles;

    for (const auto& point : currentScan.points) {
        if (point.distance < minDistance && point.distance > minRange) {
            obstacles.push_back(point.angle);
        }
    }

    return obstacles;
}

double LIDARSensor::simulateDistance(double angle, double x, double y, double heading) {
    // Simulate a simple environment with probabilistic obstacles
    double baseDistance = maxRange;

    // Simulate some walls/obstacles at certain angles
    if (rayHitsObstacle(angle, baseDistance)) {
        baseDistance = 5.0 + uniformDist(rng) * 10.0;  // Obstacle at 5-15m
    }

    // Add noise to distance measurement
    double noisyDistance = baseDistance + addNoise(baseDistance * rangeNoise);

    // Clamp to valid range
    return (std::max)(minRange, (std::min)(maxRange, noisyDistance));
}

double LIDARSensor::addNoise(double scale) {
    return noiseDist(rng) * scale;
}

bool LIDARSensor::rayHitsObstacle(double angle, double distance) {
    // Simulate obstacle detection with 15% probability
    return uniformDist(rng) < 0.15;
}
