#pragma once
#include <iostream>
#include <cstdlib>

class VisionSystem {
public:
	void captureFrame() const {
		std::cout << " Vision depth frame has been captured \n";
	}

	[[nodiscard]] bool obstacleDetected() const {
		return (std::rand() % 5 == 0);
	}
};