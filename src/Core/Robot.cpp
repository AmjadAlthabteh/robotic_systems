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
	  positionX(0.0), positionY(0.0), heading(0.0), targetHeading(0.0),
	  angularVelocity(0.0), currentSpeed(0.0), targetSpeed(0.0),
	  temperature(25.0), voltage(12.6),
	  frameCount(0), totalObstaclesDetected(0),
	  lastUpdateTime(0.0), deltaTime(0.1) {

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

	// Update LIDAR
	lidar.performScan(positionX, positionY, heading);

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

	// Check LIDAR
	auto obstacles = lidar.detectObstacles(5.0);  // 5m threshold
	if (!obstacles.empty()) {
		totalObstaclesDetected++;
		LOG_WARNING("Obstacle detected by LIDAR at " + std::to_string(obstacles.size()) + " angles");
	}
}

void Robot::updateNavigation(double dt) {
	// Update path planner with current position
	pathPlanner.updatePosition(positionX, positionY);

	// If we have an active waypoint, navigate to it
	if (pathPlanner.hasActiveWaypoint()) {
		Waypoint target = pathPlanner.getCurrentWaypoint();
		targetSpeed = target.speed;

		// Calculate desired heading
		double targetHeading = pathPlanner.getAngleToWaypoint();
		setTargetHeading(targetHeading);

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
	// Speed control with PID
	speedController.setSetpoint(targetSpeed);
	double speedCommand = speedController.compute(currentSpeed, dt);

	// Heading control - calculate heading error and use PID to control angular velocity
	double headingError = targetHeading - heading;

	// Normalize heading error to [-PI, PI]
	while (headingError > M_PI) headingError -= 2 * M_PI;
	while (headingError < -M_PI) headingError += 2 * M_PI;

	headingController.setSetpoint(targetHeading);
	angularVelocity = headingController.compute(heading, dt);

	// Apply commands to motion system
	if (totalObstaclesDetected > 0 && currentSpeed > 0) {
		motion.stop();
		targetSpeed = 0.0;
		angularVelocity = 0.0;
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
	// Simple physics simulation with acceleration limit
	double maxAccel = 2.0;  // m/s^2
	double speedDiff = targetSpeed - currentSpeed;
	double accel = std::clamp(speedDiff * 0.5, -maxAccel, maxAccel);
	currentSpeed += accel * dt;
	currentSpeed = std::clamp(currentSpeed, 0.0, RobotSpecs::MAX_SPEED);

	// Update heading based on angular velocity from PID controller
	heading += angularVelocity * dt;

	// Normalize heading to [-PI, PI]
	while (heading > M_PI) heading -= 2 * M_PI;
	while (heading < -M_PI) heading += 2 * M_PI;

	// Update position based on speed and heading
	positionX += currentSpeed * std::cos(heading) * dt;
	positionY += currentSpeed * std::sin(heading) * dt;
}

void Robot::consumePower(double dt) {
	// Power consumption based on speed
	double powerConsumption = 0.001 * currentSpeed * dt;  // kWh
	battery.consume(powerConsumption);
}

void Robot::status() const {
	std::cout << "╔════════════════════════════════════════════════════════╗\n";
	std::cout << "║               ROBOT STATUS REPORT                      ║\n";
	std::cout << "╚════════════════════════════════════════════════════════╝\n";
	std::cout << "Battery:     " << battery.getLevel() << " kWh (" << getBatteryPercentage() << "%)\n";
	std::cout << "Position:    (" << positionX << ", " << positionY << ")\n";
	std::cout << "Heading:     " << (heading * 180.0 / M_PI) << " degrees\n";
	std::cout << "Speed:       " << currentSpeed << " m/s\n";
	std::cout << "Temperature: " << temperature << " °C\n";
	std::cout << "Voltage:     " << voltage << " V\n";
	std::cout << "Obstacles:   " << totalObstaclesDetected << " detected\n";
	std::cout << "Mission:     " << getMissionStateName() << "\n";
	std::cout << "Frame:       " << frameCount << "\n";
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

