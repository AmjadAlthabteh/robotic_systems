#pragma once

#include <random>

struct GPSData {
    double latitude;   // degrees
    double longitude;  // degrees
    double altitude;   // meters
    double speed;      // m/s
    double heading;    // degrees
    int satellites;
    double hdop;       // Horizontal Dilution of Precision
    bool fixValid;
};

class GPSSensor {
private:
    GPSData currentData;
    std::mt19937 rng;
    std::normal_distribution<double> noiseDist;

    double positionNoise;  // meters
    double baseLatitude;
    double baseLongitude;

    // Conversion factor: degrees per meter at equator
    static constexpr double METERS_TO_DEGREES = 1.0 / 111320.0;

public:
    GPSSensor(double startLat = 37.7749, double startLon = -122.4194);

    void update(double x, double y, double speed, double heading);
    GPSData getData() const;

    void setNoiseLevel(double noise);
    void setBasePosition(double lat, double lon);

private:
    double addNoise(double value, double noiseLevel);
    int simulateSatelliteCount();
};
