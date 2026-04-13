#include "PIDController.hpp"

PIDController::PIDController(double proportional, double integrative, double derivative)
    : kp(proportional), ki(integrative), kd(derivative),
      setpoint(0.0), previousError(0.0), previousMeasurement(0.0), integral(0.0),
      minOutput(-1000.0), maxOutput(1000.0), integralMax(100.0) {}

void PIDController::setGains(double proportional, double integrative, double derivative) {
    kp = proportional;
    ki = integrative;
    kd = derivative;
}

void PIDController::setSetpoint(double target) {
    setpoint = target;
}

void PIDController::setOutputLimits(double min, double max) {
    minOutput = min;
    maxOutput = max;
}

void PIDController::setIntegralLimit(double limit) {
    integralMax = limit;
}

double PIDController::compute(double processVariable, double deltaTime) {
    // Calculate error
    double error = setpoint - processVariable;

    // Proportional term
    double pTerm = kp * error;

    // Integral term with anti-windup
    integral += error * deltaTime;
    integral = (std::clamp)(integral, -integralMax, integralMax);
    double iTerm = ki * integral;

    // Derivative term (derivative-on-measurement to prevent derivative kick)
    // Uses negative of rate of change of measurement instead of error
    double derivative = -(processVariable - previousMeasurement) / deltaTime;
    double dTerm = kd * derivative;

    // Calculate output
    double output = pTerm + iTerm + dTerm;

    // Clamp output to limits
    output = (std::clamp)(output, minOutput, maxOutput);

    // Update previous values
    previousError = error;
    previousMeasurement = processVariable;

    return output;
}

void PIDController::reset() {
    previousError = 0.0;
    previousMeasurement = 0.0;
    integral = 0.0;
}
