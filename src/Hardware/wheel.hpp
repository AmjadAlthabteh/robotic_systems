#pragma once
#include <iostream>
#include "../Systems/RobotSpecs.hpp"

class Wheel {
private:
	double speed{};
	double torqueLimit{};

public:
	explicit Wheel(double torque = RobotSpecs::MAX_TORQUE);
	
	void setSpeed(double newSpeed);
	void stop();

	[[nodiscard]] double getSpeed() const noexcept;
};
