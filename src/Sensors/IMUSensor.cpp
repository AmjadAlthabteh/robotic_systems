#include "IMUSensor.hpp"
#include <cmath>
#include <chrono>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

IMUSensor::IMUSensor()
    : accelNoise(0.01), gyroNoise(0.001), magNoise(0.5),
      roll(0.0), pitch(0.0), yaw(0.0) {

    auto seed = std::chrono::system_clock::now().time_since_epoch().count();
    rng.seed(static_cast<unsigned int>(seed));
    noiseDist = std::normal_distribution<double>(0.0, 1.0);

    // Initialize to gravity and earth's magnetic field
    currentData.acceleration = {0.0, 0.0, -9.81};
    currentData.gyroscope = {0.0, 0.0, 0.0};
    currentData.magnetometer = {22.5, 5.5, -42.8};  // Typical Earth field
    currentData.temperature = 25.0;
}

void IMUSensor::update(double deltaTime, double acceleration, double angularVelocity) {
    // Update gyroscope (angular velocity)
    currentData.gyroscope[0] = addNoise(0.0, gyroNoise);
    currentData.gyroscope[1] = addNoise(0.0, gyroNoise);
    currentData.gyroscope[2] = addNoise(angularVelocity, gyroNoise);

    // Update accelerometer (linear acceleration + gravity)
    currentData.acceleration[0] = addNoise(acceleration, accelNoise);
    currentData.acceleration[1] = addNoise(0.0, accelNoise);
    currentData.acceleration[2] = addNoise(-9.81, accelNoise);

    // Update orientation
    yaw += angularVelocity * deltaTime;
    if (yaw > 2 * M_PI) yaw -= 2 * M_PI;
    if (yaw < 0) yaw += 2 * M_PI;

    // Simulate slight roll and pitch from motion
    roll = addNoise(acceleration * 0.05, 0.01);
    pitch = addNoise(acceleration * 0.03, 0.01);

    // Update magnetometer (affected by orientation)
    double cosYaw = std::cos(yaw);
    double sinYaw = std::sin(yaw);
    currentData.magnetometer[0] = addNoise(22.5 * cosYaw, magNoise);
    currentData.magnetometer[1] = addNoise(22.5 * sinYaw, magNoise);
    currentData.magnetometer[2] = addNoise(-42.8, magNoise);

    // Simulate temperature drift
    currentData.temperature = 25.0 + addNoise(0.0, 0.5);
}

IMUData IMUSensor::getData() const {
    return currentData;
}

void IMUSensor::calibrate() {
    roll = 0.0;
    pitch = 0.0;
    yaw = 0.0;
}

void IMUSensor::setNoiseLevel(double accel, double gyro, double mag) {
    accelNoise = accel;
    gyroNoise = gyro;
    magNoise = mag;
}

double IMUSensor::addNoise(double value, double noiseLevel) {
    return value + noiseDist(rng) * noiseLevel;
}
