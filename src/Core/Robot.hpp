#pragma once

#include "../Systems/BatterySystem.hpp"
#include "../Systems/MotionSystem.hpp"
#include "../Systems/VisionSystem.hpp"
#include "../Sensors/IMUSensor.hpp"
#include "../Sensors/GPSSensor.hpp"
#include "../Sensors/LIDARSensor.hpp"
#include "../Controllers/PIDController.hpp"
#include "../Navigation/PathPlanner.hpp"
#include "../Mission/MissionController.hpp"
#include "../Utils/PerformanceMonitor.hpp"

class Robot {
private:
	// Core Systems
	BatterySystem battery;
	MotionSystem motion;
	VisionSystem vision;

	// Advanced Sensors
	IMUSensor imu;
	GPSSensor gps;
	LIDARSensor lidar;

	// Control Systems
	PIDController speedController;
	PIDController headingController;
	PathPlanner pathPlanner;
	MissionController missionController;

	// Monitoring
	PerformanceMonitor perfMonitor;

	// Robot State
	double positionX;
	double positionY;
	double heading;
	double currentSpeed;
	double targetSpeed;
	double temperature;
	double voltage;
	int frameCount;
	int totalObstaclesDetected;

	// Timing
	double lastUpdateTime;
	double deltaTime;

public:
	Robot();

	void step();
	void update(double dt);
	void status() const;

	// Enhanced functionality
	void initialize();
	void setTargetSpeed(double speed);
	void setTargetHeading(double angle);
	void addWaypoint(double x, double y, double speed = 1.5);
	void startMission(const MissionParams& mission);

	// Sensor access
	IMUData getIMUData() const { return imu.getData(); }
	GPSData getGPSData() const { return gps.getData(); }
	LIDARScan getLIDARScan() const { return lidar.getScan(); }

	// State access
	double getPositionX() const { return positionX; }
	double getPositionY() const { return positionY; }
	double getHeading() const { return heading; }
	double getCurrentSpeed() const { return currentSpeed; }
	double getBatteryLevel() const { return battery.getLevel(); }
	double getBatteryPercentage() const { return (battery.getLevel() / 0.864) * 100.0; }
	int getObstaclesDetected() const { return totalObstaclesDetected; }
	double getTemperature() const { return temperature; }
	double getVoltage() const { return voltage; }

	MissionState getMissionState() const { return missionController.getState(); }
	std::string getMissionStateName() const { return missionController.getStateName(); }

	PerformanceMonitor& getPerformanceMonitor() { return perfMonitor; }

private:
	void updateSensors(double dt);
	void updateControl(double dt);
	void updateNavigation(double dt);
	void updateMission(double dt);
	void detectObstacles();
	void consumePower(double dt);
	void updatePhysics(double dt);
};
