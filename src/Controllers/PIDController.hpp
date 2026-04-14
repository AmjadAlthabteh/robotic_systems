#pragma once

#include <algorithm>
#include <cmath>

class PIDController {
private:
    double kp;  // Proportional gain
    double ki;  // Integral gain
    double kd;  // Derivative gain

    double setpoint;
    double previousError;
    double previousMeasurement;  // For derivative-on-measurement
    double integral;

    double minOutput;
    double maxOutput;

    double integralMax;  // Anti-windup limit

public:
    PIDController(double proportional = 1.0, double integrative = 0.1, double derivative = 0.05);

    void setGains(double proportional, double integrative, double derivative);
    void setSetpoint(double target);
    void setOutputLimits(double min, double max);
    void setIntegralLimit(double limit);

    double compute(double processVariable, double deltaTime);
    void reset();

    double getSetpoint() const noexcept { return setpoint; }
    double getProportionalGain() const noexcept { return kp; }
    double getIntegralGain() const noexcept { return ki; }
    double getDerivativeGain() const noexcept { return kd; }
    double getError() const noexcept { return previousError; }
    double getIntegral() const noexcept { return integral; }

    // Performance stats
    bool isStable(double tolerance = 0.05) const noexcept {
        return std::abs(previousError) < tolerance;
    }
    double getOutputRange() const noexcept { return maxOutput - minOutput; }
};
