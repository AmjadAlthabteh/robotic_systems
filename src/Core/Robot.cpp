#include "Robot.hpp"
#include "../Utils/Logger.hpp"
#include <iostream>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Robot::Robot()
	: speedController(1.2, 0.1, 0.05),
	  headingController(2.0, 0.05, 0.1),
	  positionX(0.0), positionY(0.0), heading(0.0),
	  currentSpeed(0.0), targetSpeed(0.0),
	  temperature(25.0), voltage(12.6),
	  frameCount(0), totalObstaclesDetected(0),
	  lastUpdateTime(0.0), deltaTime(0.1) {

	// Configure PID controllers
	speedController.setOutputLimits(0.0, RobotSpecs::MAX_SPEED);
	headingController.setOutputLimits(-1.0, 1.0);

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

	// Heading control (simplified - would normally control differential drive)
	headingController.setSetpoint(0.0);  // Error-based control
	double headingCommand = headingController.compute(0.0, dt);

	// Apply commands to motion system
	if (totalObstaclesDetected > 0 && currentSpeed > 0) {
		motion.stop();
		targetSpeed = 0.0;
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
	// Simple physics simulation
	currentSpeed += (targetSpeed - currentSpeed) * 0.1;  // Smooth acceleration

	// Update position based on speed and heading
	positionX += currentSpeed * std::cos(heading) * dt;
	positionY += currentSpeed * std::sin(heading) * dt;

	// Update heading (simplified - would use differential drive model)
	// heading += angularVelocity * dt;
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
	heading = angle;
	while (heading > M_PI) heading -= 2 * M_PI;
	while (heading < -M_PI) heading += 2 * M_PI;
}

void Robot::addWaypoint(double x, double y, double speed) {
	pathPlanner.addWaypoint(x, y, speed);
	LOG_INFO("Waypoint added: (" + std::to_string(x) + ", " + std::to_string(y) + ")");
}

void Robot::startMission(const MissionParams& mission) {
	missionController.loadMission(mission);
	missionController.startMission();
}

