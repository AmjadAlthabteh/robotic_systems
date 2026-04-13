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

    double getSetpoint() const { return setpoint; }
    double getProportionalGain() const { return kp; }
    double getIntegralGain() const { return ki; }
    double getDerivativeGain() const { return kd; }
    double getError() const { return previousError; }
    double getIntegral() const { return integral; }
};
