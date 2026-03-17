#pragma once

#include <array>
#include <random>

struct IMUData {
    std::array<double, 3> acceleration;  // m/s^2 in x, y, z
    std::array<double, 3> gyroscope;     // rad/s around x, y, z
    std::array<double, 3> magnetometer;  // μT in x, y, z
    double temperature;                   // Celsius
};

class IMUSensor {
private:
    IMUData currentData;
    std::mt19937 rng;
    std::normal_distribution<double> noiseDist;

    double accelNoise;
    double gyroNoise;
    double magNoise;

    // Simulated orientation
    double roll;
    double pitch;
    double yaw;

public:
    IMUSensor();

    void update(double deltaTime, double acceleration, double angularVelocity);
    IMUData getData() const;

    double getRoll() const { return roll; }
    double getPitch() const { return pitch; }
    double getYaw() const { return yaw; }

    void calibrate();
    void setNoiseLevel(double accel, double gyro, double mag);

private:
    double addNoise(double value, double noiseLevel);
};
