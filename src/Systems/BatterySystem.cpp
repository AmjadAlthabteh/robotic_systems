#include "BatterySystem.hpp"

BatterySystem::BatterySystem()
	: levelKWH(RobotSpecs::BATTERY_CAP_KWH),
	  maxCapacityKWH(RobotSpecs::BATTERY_CAP_KWH),
	  cycleCount(0.0),
	  temperature(25.0),
	  internalResistance(0.05) {
}

void BatterySystem::consume(double amount) {
	levelKWH -= amount;
	if (levelKWH < 0)
		levelKWH = 0;
}

void BatterySystem::consumeRealistic(double powerDraw, double currentSpeed, double temp, double dt) {
	temperature = temp;

	// Calculate realistic power consumption with non-linear effects
	double baseConsumption = powerDraw * dt;

	// Discharge efficiency decreases at high current draws (Peukert's law simplified)
	double dischargeEfficiency = calculateDischargeEfficiency(powerDraw);

	// Temperature affects battery performance
	double tempEffect = calculateTemperatureEffect(temp);

	// Internal resistance causes power loss (I²R losses)
	double current = powerDraw / 12.0;  // Assuming 12V nominal
	double resistiveLoss = current * current * internalResistance * dt / 3600.0;

	// Total consumption with realistic effects
	double totalConsumption = baseConsumption * dischargeEfficiency * tempEffect + resistiveLoss;

	levelKWH -= totalConsumption;
	if (levelKWH < 0) levelKWH = 0;

	// Track cycle count (simplified: every 10% depth of discharge = 0.1 cycle)
	cycleCount += totalConsumption / maxCapacityKWH;

	// Battery degrades over time
	maxCapacityKWH *= (1.0 - DEGRADATION_RATE * cycleCount * dt / 3600.0);
}

double BatterySystem::calculateDischargeEfficiency(double powerDraw) const {
	// Peukert effect: higher discharge rates reduce effective capacity
	// At nominal rate (0.1 kW), efficiency = 1.0
	// At high rate (1.0 kW), efficiency drops
	double normalizedRate = powerDraw / 0.1;
	double peukertExponent = 1.15;  // Typical for Li-ion
	return 1.0 / std::pow(normalizedRate, peukertExponent - 1.0);
}

double BatterySystem::calculateTemperatureEffect(double temp) const {
	// Battery capacity decreases away from optimal temperature
	double tempDiff = std::abs(temp - TEMP_EFFICIENCY_OPTIMAL);
	double tempFactor = 1.0 - (tempDiff * TEMP_COEFFICIENT / 100.0);
	return std::max(0.5, std::min(1.0, tempFactor));  // Clamp between 50-100%
}

double BatterySystem::getLevel() const noexcept {
	return levelKWH;
}

double BatterySystem::getHealthPercentage() const noexcept {
	return (maxCapacityKWH / RobotSpecs::BATTERY_CAP_KWH) * 100.0;
}