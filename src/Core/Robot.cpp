#include "Robot.hpp"
#include "../Utils/Logger.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Robot::Robot()
	: speedController(1.2, 0.1, 0.05),
	  headingController(2.0, 0.05, 0.1),
	  positionX(0.0), positionY(0.0), fusedPositionX(0.0), fusedPositionY(0.0),
	  heading(0.0), targetHeading(0.0),
	  angularVelocity(0.0), currentSpeed(0.0), targetSpeed(0.0),
	  previousSpeed(0.0), currentAcceleration(0.0),
	  temperature(25.0), voltage(12.6),
	  lastUpdateTime(0.0), deltaTime(0.1),
	  gpsWeight(0.7), imuWeight(0.3),
	  frameCount(0), totalObstaclesDetected(0),
	  avoidanceActive(false), avoidanceAngle(0.0),
	  safetySpeedLimit(RobotSpecs::MAX_SPEED), closestObstacleDistance(100.0),
	  totalDistanceTraveled(0.0), totalEnergyConsumed(0.0),
	  operatingMode(RobotSpecs::OperatingMode::NORMAL) {

	// Configure PID controllers
	speedController.setOutputLimits(0.0, RobotSpecs::MAX_SPEED);
	headingController.setOutputLimits(-2.0, 2.0);  // rad/s angular velocity limits

	LOG_INFO("Robot initialized with advanced systems");
}

void Robot::initialize() {
	LOG_INFO("Initializing robot subsystems...");

	// Calibrate IMU
	imu.calibrate();
	LOG_INFO("IMU calibrated");

	// Set GPS base position (San Francisco coordinates)
	gps.setBasePosition(37.7749, -122.4194);
	LOG_INFO("GPS base position set");

	// Configure LIDAR
	lidar.setResolution(360);
	lidar.setMaxRange(30.0);
	LOG_INFO("LIDAR configured");

	// Initialize mission
	MissionParams explorationMission = MissionController::createExplorationMission("Autonomous Exploration");
	missionController.loadMission(explorationMission);
	LOG_INFO("Mission loaded: " + explorationMission.name);

	// Add some waypoints for autonomous navigation
	addWaypoint(10.0, 10.0, 1.5);
	addWaypoint(20.0, 15.0, 1.8);
	addWaypoint(25.0, 5.0, 1.5);
	addWaypoint(15.0, -5.0, 1.2);
	addWaypoint(0.0, 0.0, 1.0);

	LOG_INFO("System initialization complete");
}

void Robot::step() {
	perfMonitor.startTimer("MainLoop");

	// Legacy compatibility - single step
	update(0.1);

	perfMonitor.stopTimer("MainLoop");
}

void Robot::stop() {
	targetSpeed = 0.0;
	currentSpeed = 0.0;
	angularVelocity = 0.0;
	motion.stop();
	LOG_WARNING("Robot emergency stop activated");
}

void Robot::update(double dt) {
	deltaTime = dt;
	frameCount++;

	perfMonitor.startTimer("SensorUpdate");
	updateSensors(dt);
	perfMonitor.stopTimer("SensorUpdate");

	perfMonitor.startTimer("ObstacleDetection");
	detectObstacles();
	perfMonitor.stopTimer("ObstacleDetection");

	perfMonitor.startTimer("NavigationUpdate");
	updateNavigation(dt);
	perfMonitor.stopTimer("NavigationUpdate");

	perfMonitor.startTimer("ControlUpdate");
	updateControl(dt);
	perfMonitor.stopTimer("ControlUpdate");

	perfMonitor.startTimer("MissionUpdate");
	updateMission(dt);
	perfMonitor.stopTimer("MissionUpdate");

	perfMonitor.startTimer("PhysicsUpdate");
	updatePhysics(dt);
	perfMonitor.stopTimer("PhysicsUpdate");

	consumePower(dt);

	// Record trajectory if active
	if (trajectoryRecorder.recording()) {
		trajectoryRecorder.recordPoint(frameCount * deltaTime, positionX, positionY, heading, currentSpeed);
	}

	// Log telemetry
	Logger::getInstance().logTelemetry(battery.getLevel(), currentSpeed, positionX, positionY, heading * 180.0 / M_PI);
}

void Robot::updateSensors(double dt) {
	// Update IMU
	imu.update(dt, currentSpeed, 0.0);

	// Update GPS
	gps.update(positionX, positionY, currentSpeed, heading * 180.0 / M_PI);

	// Sensor fusion: Combine GPS and IMU for better position estimate
	// GPS is accurate but slow, IMU is fast but drifts
	GPSData gpsData = gps.getData();
	IMUData imuData = imu.getData();

	// Simple complementary filter
	// Adjust weights based on GPS quality
	double adaptiveGpsWeight = gpsWeight;
	if (gpsData.satellites < 6) {
		adaptiveGpsWeight = 0.3;  // Trust GPS less with fewer satellites
	}
	double adaptiveImuWeight = 1.0 - adaptiveGpsWeight;

	// Fuse position estimates
	fusedPositionX = adaptiveGpsWeight * positionX + adaptiveImuWeight * fusedPositionX;
	fusedPositionY = adaptiveGpsWeight * positionY + adaptiveImuWeight * fusedPositionY;

	// Update LIDAR with fused position
	lidar.performScan(fusedPositionX, fusedPositionY, heading);

	// Update vision
	vision.captureFrame();

	// Simulate temperature increase with usage
	temperature = 25.0 + (currentSpeed / RobotSpecs::MAX_SPEED) * 15.0 + (std::rand() % 100) / 100.0;

	// Simulate voltage based on battery level
	voltage = 10.5 + (getBatteryPercentage() / 100.0) * 2.5;
}

void Robot::detectObstacles() {
	// Check vision system
	if (vision.obstacleDetected()) {
		totalObstaclesDetected++;
		LOG_WARNING("Obstacle detected by vision system!");
	}

	// Check LIDAR for nearby obstacles
	auto obstacles = lidar.detectObstacles(5.0);  // 5m threshold
	if (!obstacles.empty()) {
		totalObstaclesDetected++;
		LOG_WARNING("Obstacle detected by LIDAR at " + std::to_string(obstacles.size()) + " angles");

		// Trigger obstacle avoidance
		performObstacleAvoidance();
	} else {
		avoidanceActive = false;
	}
}

void Robot::performObstacleAvoidance() {
	// Simple reactive avoidance: find best direction to turn
	auto scan = lidar.getScan();

	// Calculate obstacle density in sectors and find closest obstacle
	const int numSectors = 8;
	std::vector<int> sectorCounts(numSectors, 0);
	double sectorSize = (2 * M_PI) / numSectors;
	closestObstacleDistance = 100.0;  // Reset to max

	for (const auto& point : scan.points) {
		// Track closest obstacle
		if (point.distance < closestObstacleDistance) {
			closestObstacleDistance = point.distance;
		}

		if (point.distance < 3.0) {  // Critical distance
			int sector = static_cast<int>(point.angle / sectorSize);
			if (sector >= 0 && sector < numSectors) {
				sectorCounts[sector]++;
			}
		}
	}

	// Calculate adaptive speed limit based on closest obstacle
	// Speed limit formula: v_max = sqrt(2 * decel * distance)
	// Assuming 2 m/s^2 deceleration capability
	double safeDecel = 2.0;
	safetySpeedLimit = std::sqrt(2.0 * safeDecel * std::max(0.5, closestObstacleDistance - 0.5));
	safetySpeedLimit = std::min(safetySpeedLimit, RobotSpecs::MAX_SPEED);

	// Log speed limiting
	if (safetySpeedLimit < RobotSpecs::MAX_SPEED) {
		LOG_INFO("Safety speed limit: " + std::to_string(safetySpeedLimit) +
		         " m/s (obstacle at " + std::to_string(closestObstacleDistance) + "m)");
	}

	// Find clearest sector
	int clearest = 0;
	int minObstacles = sectorCounts[0];
	for (int i = 1; i < numSectors; i++) {
		if (sectorCounts[i] < minObstacles) {
			minObstacles = sectorCounts[i];
			clearest = i;
		}
	}

	// Calculate avoidance angle toward clearest sector
	avoidanceAngle = (clearest * sectorSize) + (sectorSize / 2.0);

	// Normalize to [-PI, PI]
	while (avoidanceAngle > M_PI) avoidanceAngle -= 2 * M_PI;
	while (avoidanceAngle < -M_PI) avoidanceAngle += 2 * M_PI;

	avoidanceActive = true;
	LOG_INFO("Avoidance active: turning to sector " + std::to_string(clearest));
}

void Robot::updateNavigation(double dt) {
	// Update path planner with current position
	pathPlanner.updatePosition(positionX, positionY);

	// If obstacle avoidance is active, override navigation
	if (avoidanceActive) {
		// Slow down and turn toward clear direction
		targetSpeed = std::min(targetSpeed, 0.5);  // Reduce speed
		setTargetHeading(heading + avoidanceAngle);  // Turn toward clear path
		return;
	}

	// Normal waypoint navigation
	if (pathPlanner.hasActiveWaypoint()) {
		Waypoint target = pathPlanner.getCurrentWaypoint();
		targetSpeed = target.speed;

		// Calculate desired heading
		double desiredHeading = pathPlanner.getAngleToWaypoint();
		setTargetHeading(desiredHeading);

		// Check if waypoint reached
		if (pathPlanner.isWaypointReached()) {
			LOG_INFO("Waypoint reached!");
			pathPlanner.advanceToNextWaypoint();
		}
	} else {
		targetSpeed = 0.0;
	}
}

void Robot::updateControl(double dt) {
	// Apply safety speed limit
	double limitedTargetSpeed = std::min(targetSpeed, safetySpeedLimit);

	// Speed control with PID
	speedController.setSetpoint(limitedTargetSpeed);
	double speedCommand = speedController.compute(currentSpeed, dt);

	// Heading control - calculate heading error and use PID to control angular velocity
	double headingError = targetHeading - heading;

	// Normalize heading error to [-PI, PI]
	while (headingError > M_PI) headingError -= 2 * M_PI;
	while (headingError < -M_PI) headingError += 2 * M_PI;

	headingController.setSetpoint(targetHeading);
	angularVelocity = headingController.compute(heading, dt);

	// Apply commands to motion system
	// Emergency stop only for imminent collision (< 0.5m)
	if (closestObstacleDistance < 0.5) {
		motion.stop();
		targetSpeed = 0.0;
		angularVelocity = 0.0;
		LOG_CRITICAL("Emergency stop! Obstacle at " + std::to_string(closestObstacleDistance) + "m");
	} else {
		motion.drive(speedCommand);
	}
}

void Robot::updateMission(double dt) {
	missionController.update(dt);

	// Auto-start mission if initialized
	if (missionController.getState() == MissionState::INITIALIZING && frameCount == 5) {
		missionController.startMission();
		LOG_INFO("Mission started automatically");
	}
}

void Robot::updatePhysics(double dt) {
	// Store previous position for distance calculation
	double prevX = positionX;
	double prevY = positionY;

	// Store previous speed for acceleration calculation
	previousSpeed = currentSpeed;

	// Get mode profile for performance limits
	const auto& profile = RobotSpecs::MODE_PROFILES[static_cast<int>(operatingMode)];

	// Simple physics simulation with mode-adjusted acceleration
	double maxAccel = 2.0 * profile.accelerationMultiplier;  // m/s^2
	double speedDiff = targetSpeed - currentSpeed;
	double accel = std::clamp(speedDiff * 0.5, -maxAccel, maxAccel);
	currentSpeed += accel * dt;

	// Calculate actual acceleration
	if (dt > 0.0) {
		currentAcceleration = (currentSpeed - previousSpeed) / dt;
	}

	// Apply mode speed limit
	double modeMaxSpeed = RobotSpecs::MAX_SPEED * profile.maxSpeedMultiplier;
	currentSpeed = std::clamp(currentSpeed, 0.0, modeMaxSpeed);

	// Update heading based on angular velocity from PID controller
	heading += angularVelocity * dt;

	// Normalize heading to [-PI, PI]
	while (heading > M_PI) heading -= 2 * M_PI;
	while (heading < -M_PI) heading += 2 * M_PI;

	// Update position based on speed and heading
	positionX += currentSpeed * std::cos(heading) * dt;
	positionY += currentSpeed * std::sin(heading) * dt;

	// Track total distance traveled
	double dx = positionX - prevX;
	double dy = positionY - prevY;
	totalDistanceTraveled += std::sqrt(dx * dx + dy * dy);
}

void Robot::consumePower(double dt) {
	// Get mode profile for power multiplier
	const auto& profile = RobotSpecs::MODE_PROFILES[static_cast<int>(operatingMode)];

	// Realistic power consumption model
	// Base power (electronics, sensors): 0.05 kW
	// Motion power: proportional to speed squared (aerodynamic drag) + linear (rolling resistance)
	double basePower = 0.05;
	double motionPower = 0.02 * currentSpeed + 0.01 * currentSpeed * currentSpeed;
	double totalPower = (basePower + motionPower) * profile.powerConsumptionMultiplier;  // kW

	// Track total energy consumed
	totalEnergyConsumed += totalPower * dt;

	// Use realistic battery model with temperature and efficiency effects
	battery.consumeRealistic(totalPower, currentSpeed, temperature, dt);
}

double Robot::getDistanceTraveled() const noexcept {
	return totalDistanceTraveled;
}

double Robot::getAverageSpeed() const noexcept {
	double totalTime = frameCount * deltaTime;
	return (totalTime > 0.0) ? (totalDistanceTraveled / totalTime) : 0.0;
}

double Robot::getTimeToCollision() const noexcept {
	// Calculate time to collision based on current speed and closest obstacle
	// TTC = distance / velocity (assuming constant velocity)
	if (currentSpeed < 0.01) {
		return 999.0;  // Robot is stopped, no collision imminent
	}

	if (closestObstacleDistance > 50.0) {
		return 999.0;  // Obstacle too far to be a concern
	}

	// Calculate TTC with safety buffer (0.5m)
	double effectiveDistance = std::max(0.0, closestObstacleDistance - 0.5);
	double ttc = effectiveDistance / currentSpeed;

	return ttc;
}

void Robot::setOperatingMode(RobotSpecs::OperatingMode mode) {
	operatingMode = mode;
	const auto& profile = RobotSpecs::MODE_PROFILES[static_cast<int>(mode)];
	LOG_INFO("Operating mode changed to " + std::string(profile.name));
}

const char* Robot::getOperatingModeName() const noexcept {
	return RobotSpecs::MODE_PROFILES[static_cast<int>(operatingMode)].name;
}

void Robot::status() const {
	std::cout << "╔════════════════════════════════════════════════════════╗\n";
	std::cout << "║               ROBOT STATUS REPORT                      ║\n";
	std::cout << "╚════════════════════════════════════════════════════════╝\n";
	std::cout << "Battery:        " << battery.getLevel() << " kWh (" << getBatteryPercentage() << "%)\n";
	std::cout << "Battery Health: " << battery.getHealthPercentage() << "%\n";
	std::cout << "Cycles:         " << battery.getCycles() << "\n";
	std::cout << "Position:       (" << positionX << ", " << positionY << ")\n";
	std::cout << "Fused Pos:      (" << fusedPositionX << ", " << fusedPositionY << ")\n";
	std::cout << "Heading:        " << (heading * 180.0 / M_PI) << " degrees\n";
	std::cout << "Speed:          " << currentSpeed << " m/s (target: " << targetSpeed << ")\n";
	std::cout << "Temperature:    " << temperature << " °C\n";
	std::cout << "Voltage:        " << voltage << " V\n";
	std::cout << "Obstacles:      " << totalObstaclesDetected << " detected\n";
	std::cout << "Avoidance:      " << (avoidanceActive ? "ACTIVE" : "Inactive") << "\n";
	std::cout << "Mission:        " << getMissionStateName() << "\n";
	std::cout << "Frame:          " << frameCount << "\n";
}

void Robot::setTargetSpeed(double speed) {
	targetSpeed = (std::max)(0.0, (std::min)(RobotSpecs::MAX_SPEED, speed));
}

void Robot::setTargetHeading(double angle) {
	targetHeading = angle;
	// Normalize to [-PI, PI]
	while (targetHeading > M_PI) targetHeading -= 2 * M_PI;
	while (targetHeading < -M_PI) targetHeading += 2 * M_PI;
}

void Robot::addWaypoint(double x, double y, double speed) {
	pathPlanner.addWaypoint(x, y, speed);
	LOG_INFO("Waypoint added: (" + std::to_string(x) + ", " + std::to_string(y) + ")");
}

void Robot::startMission(const MissionParams& mission) {
	missionController.loadMission(mission);
	missionController.startMission();
}

void Robot::adjustSpeedPID(double kp_delta, double ki_delta, double kd_delta) {
	double kp = speedController.getProportionalGain() + kp_delta;
	double ki = speedController.getIntegralGain() + ki_delta;
	double kd = speedController.getDerivativeGain() + kd_delta;

	// Clamp to reasonable ranges
	kp = std::clamp(kp, 0.0, 10.0);
	ki = std::clamp(ki, 0.0, 5.0);
	kd = std::clamp(kd, 0.0, 2.0);

	speedController.setGains(kp, ki, kd);
	LOG_INFO("Speed PID updated: Kp=" + std::to_string(kp) + ", Ki=" + std::to_string(ki) + ", Kd=" + std::to_string(kd));
}

void Robot::adjustHeadingPID(double kp_delta, double ki_delta, double kd_delta) {
	double kp = headingController.getProportionalGain() + kp_delta;
	double ki = headingController.getIntegralGain() + ki_delta;
	double kd = headingController.getDerivativeGain() + kd_delta;

	// Clamp to reasonable ranges
	kp = std::clamp(kp, 0.0, 10.0);
	ki = std::clamp(ki, 0.0, 5.0);
	kd = std::clamp(kd, 0.0, 2.0);

	headingController.setGains(kp, ki, kd);
	LOG_INFO("Heading PID updated: Kp=" + std::to_string(kp) + ", Ki=" + std::to_string(ki) + ", Kd=" + std::to_string(kd));
}

// Trajectory Recorder Implementation
bool TrajectoryRecorder::saveToFile(const std::string& filename) const {
	std::ofstream file(filename);
	if (!file.is_open()) {
		return false;
	}

	file << "# Trajectory Recording\n";
	file << "# timestamp,x,y,heading,speed\n";
	file << std::fixed << std::setprecision(6);

	for (const auto& point : trajectory) {
		file << point.timestamp << ","
		     << point.x << ","
		     << point.y << ","
		     << point.heading << ","
		     << point.speed << "\n";
	}

	file.close();
	return true;
}

bool TrajectoryRecorder::loadFromFile(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open()) {
		return false;
	}

	trajectory.clear();
	std::string line;

	// Skip header lines
	while (std::getline(file, line)) {
		if (line.empty() || line[0] == '#') continue;

		std::stringstream ss(line);
		std::string token;
		TrajectoryPoint point;

		std::getline(ss, token, ',');
		point.timestamp = std::stod(token);

		std::getline(ss, token, ',');
		point.x = std::stod(token);

		std::getline(ss, token, ',');
		point.y = std::stod(token);

		std::getline(ss, token, ',');
		point.heading = std::stod(token);

		std::getline(ss, token, ',');
		point.speed = std::stod(token);

		trajectory.push_back(point);
	}

	file.close();
	return true;
}

