#include "GPSSensor.hpp"
#include <chrono>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

GPSSensor::GPSSensor(double startLat, double startLon)
    : positionNoise(2.0), baseLatitude(startLat), baseLongitude(startLon) {

    auto seed = std::chrono::system_clock::now().time_since_epoch().count();
    rng.seed(static_cast<unsigned int>(seed) + 1000);
    noiseDist = std::normal_distribution<double>(0.0, 1.0);

    currentData.latitude = baseLatitude;
    currentData.longitude = baseLongitude;
    currentData.altitude = 0.0;
    currentData.speed = 0.0;
    currentData.heading = 0.0;
    currentData.satellites = 12;
    currentData.hdop = 1.0;
    currentData.fixValid = true;
}

void GPSSensor::update(double x, double y, double speed, double heading) {
    // Convert local coordinates to lat/lon with noise
    double noisyX = addNoise(x, positionNoise);
    double noisyY = addNoise(y, positionNoise);

    currentData.latitude = baseLatitude + (noisyY * METERS_TO_DEGREES);
    currentData.longitude = baseLongitude + (noisyX * METERS_TO_DEGREES / std::cos(baseLatitude * M_PI / 180.0));

    currentData.altitude = addNoise(0.0, 1.0);
    currentData.speed = addNoise(speed, 0.1);
    currentData.heading = heading;

    currentData.satellites = simulateSatelliteCount();
    currentData.hdop = 0.8 + addNoise(0.0, 0.2);
    currentData.fixValid = (currentData.satellites >= 4);
}

GPSData GPSSensor::getData() const {
    return currentData;
}

void GPSSensor::setNoiseLevel(double noise) {
    positionNoise = noise;
}

void GPSSensor::setBasePosition(double lat, double lon) {
    baseLatitude = lat;
    baseLongitude = lon;
}

double GPSSensor::addNoise(double value, double noiseLevel) {
    return value + noiseDist(rng) * noiseLevel;
}

int GPSSensor::simulateSatelliteCount() {
    // Simulate realistic satellite count (4-14)
    int base = 10;
    int noise = static_cast<int>(noiseDist(rng) * 2);
    int count = base + noise;
    return (std::max)(4, (std::min)(14, count));
}
