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
#include "../Systems/RobotSpecs.hpp"
#include <vector>
#include <string>

// Trajectory recording structure
struct TrajectoryPoint {
    double timestamp;
    double x;
    double y;
    double heading;
    double speed;
};

class TrajectoryRecorder {
private:
    std::vector<TrajectoryPoint> trajectory;
    bool isRecording;
    double startTime;

public:
    TrajectoryRecorder() : isRecording(false), startTime(0.0) {}

    void startRecording() { isRecording = true; trajectory.clear(); startTime = 0.0; }
    void stopRecording() { isRecording = false; }
    bool recording() const { return isRecording; }

    void recordPoint(double time, double x, double y, double heading, double speed) {
        if (!isRecording) return;
        if (startTime == 0.0) startTime = time;
        trajectory.push_back({time - startTime, x, y, heading, speed});
    }

    const std::vector<TrajectoryPoint>& getTrajectory() const { return trajectory; }
    size_t getPointCount() const { return trajectory.size(); }

    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
};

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
	TrajectoryRecorder trajectoryRecorder;

	// Robot State (cache-aligned for better performance)
	alignas(64) double positionX;
	double positionY;
	double fusedPositionX;  // Sensor fusion result
	double fusedPositionY;  // Sensor fusion result
	double heading;
	double targetHeading;
	double angularVelocity;
	double currentSpeed;
	double targetSpeed;
	double previousSpeed;  // For acceleration calculation
	double currentAcceleration;  // Current acceleration
	double temperature;
	double voltage;
	double lastUpdateTime;
	double deltaTime;

	// Sensor fusion weights
	double gpsWeight;
	double imuWeight;

	// Integer counters (grouped together)
	int frameCount;
	int totalObstaclesDetected;

	// Obstacle avoidance state
	bool avoidanceActive;
	double avoidanceAngle;
	double safetySpeedLimit;
	double closestObstacleDistance;

	// Mission statistics
	double totalDistanceTraveled;
	double totalEnergyConsumed;

	// Operating mode
	RobotSpecs::OperatingMode operatingMode;

public:
	Robot();

	void step();
	void update(double dt);
	void stop();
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
	double getPositionX() const noexcept { return positionX; }
	double getPositionY() const noexcept { return positionY; }
	double getHeading() const noexcept { return heading; }
	double getCurrentSpeed() const noexcept { return currentSpeed; }
	double getBatteryLevel() const noexcept { return battery.getLevel(); }
	double getBatteryPercentage() const noexcept { return (battery.getLevel() / 0.864) * 100.0; }
	int getObstaclesDetected() const noexcept { return totalObstaclesDetected; }
	double getTemperature() const noexcept { return temperature; }
	double getVoltage() const noexcept { return voltage; }
	double getSafetySpeedLimit() const noexcept { return safetySpeedLimit; }
	double getClosestObstacle() const noexcept { return closestObstacleDistance; }
	double getDistanceTraveled() const noexcept;
	double getAverageSpeed() const noexcept;
	double getAcceleration() const noexcept { return currentAcceleration; }
	double getTimeToCollision() const noexcept;  // Calculate TTC based on speed and obstacle distance

	// PID tuning access
	PIDController& getSpeedController() { return speedController; }
	PIDController& getHeadingController() { return headingController; }
	void adjustSpeedPID(double kp_delta, double ki_delta, double kd_delta);
	void adjustHeadingPID(double kp_delta, double ki_delta, double kd_delta);

	// Trajectory recording
	TrajectoryRecorder& getTrajectoryRecorder() { return trajectoryRecorder; }
	void startRecordingTrajectory() { trajectoryRecorder.startRecording(); }
	void stopRecordingTrajectory() { trajectoryRecorder.stopRecording(); }
	bool saveTrajectory(const std::string& filename) { return trajectoryRecorder.saveToFile(filename); }
	bool loadTrajectory(const std::string& filename) { return trajectoryRecorder.loadFromFile(filename); }

	// Operating mode control
	void setOperatingMode(RobotSpecs::OperatingMode mode);
	RobotSpecs::OperatingMode getOperatingMode() const noexcept { return operatingMode; }
	const char* getOperatingModeName() const noexcept;

	MissionState getMissionState() const { return missionController.getState(); }
	std::string getMissionStateName() const { return missionController.getStateName(); }

	PerformanceMonitor& getPerformanceMonitor() { return perfMonitor; }

private:
	void updateSensors(double dt);
	void updateControl(double dt);
	void updateNavigation(double dt);
	void updateMission(double dt);
	void detectObstacles();
	void performObstacleAvoidance();
	void consumePower(double dt);
	void updatePhysics(double dt);
};
