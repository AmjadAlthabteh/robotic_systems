#pragma once
#include "RobotSpecs.hpp"

class BatterySystem {
private:
	double levelKWH;

public:
	BatterySystem();

	void consume(double amount);
	[[nodiscard]] double getLevel() const noexcept;
};


