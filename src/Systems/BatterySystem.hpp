#pragma once
#include "RobotSpecs.hpp"
#include <cmath>

class BatterySystem {
private:
	double levelKWH;
	double maxCapacityKWH;
	double cycleCount;
	double temperature;
	double internalResistance;

	// Battery degradation parameters
	static constexpr double DEGRADATION_RATE = 0.001;  // per cycle
	static constexpr double TEMP_EFFICIENCY_OPTIMAL = 25.0;  // Celsius
	static constexpr double TEMP_COEFFICIENT = 0.02;  // capacity loss per degree

public:
	BatterySystem();

	void consume(double amount);
	void consumeRealistic(double powerDraw, double currentSpeed, double temp, double dt);
	[[nodiscard]] double getLevel() const noexcept;
	[[nodiscard]] double getMaxCapacity() const noexcept { return maxCapacityKWH; }
	[[nodiscard]] double getCycles() const noexcept { return cycleCount; }
	[[nodiscard]] double getHealthPercentage() const noexcept;

private:
	double calculateDischargeEfficiency(double powerDraw) const;
	double calculateTemperatureEffect(double temp) const;
};


