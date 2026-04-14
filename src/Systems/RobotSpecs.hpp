#pragma once

/**
 * @namespace RobotSpecs
 * @brief Central repository for robot specifications and tunable parameters
 *
 * All robot physical characteristics, performance limits, and tunable
 * parameters are defined here for easy modification and maintenance.
 */
namespace RobotSpecs {
	// ========== Physical Specifications ==========
	constexpr double MAX_SPEED = 2.0;          // Maximum speed in m/s
	constexpr double MAX_TORQUE = 260.0;       // Maximum torque in Nm
	constexpr double WEIGHT = 75.0;            // Robot weight in kg
	constexpr int WHEEL_COUNT = 4;             // Number of wheels (degrees of freedom)

	// ========== Battery Specifications ==========
	constexpr double BATTERY_CAP_KWH = 0.864;  // Battery capacity in kWh
	constexpr double BATTERY_AMP_HOUR = 16.0;  // Battery capacity in Ah
	constexpr double LOW_BATTERY_THRESHOLD = 0.15;  // Low battery warning at 15%

	// ========== Control System Parameters ==========
	constexpr double ACCELERATION_SMOOTHING = 0.1;  // Smoothing factor for acceleration (0-1)
	constexpr double HEADING_CONTROL_GAIN = 0.5;    // Gain for heading control

	// ========== Navigation Parameters ==========
	constexpr double WAYPOINT_TOLERANCE = 0.5;      // Distance threshold to consider waypoint reached (meters)
	constexpr double OBSTACLE_DISTANCE_THRESHOLD = 5.0;  // Distance to consider obstacle a threat (meters)
	constexpr double PATH_SMOOTHING_WEIGHT = 0.3;   // Weight for path smoothing algorithm

	// ========== Sensor Specifications ==========
	// LIDAR
	constexpr double LIDAR_MAX_RANGE = 30.0;        // Maximum LIDAR range in meters
	constexpr double LIDAR_MIN_RANGE = 0.1;         // Minimum LIDAR range in meters
	constexpr int LIDAR_RESOLUTION = 360;           // Number of LIDAR rays (1 per degree)
	constexpr double LIDAR_OBSTACLE_PROBABILITY = 0.15;  // Probability of detecting random obstacle

	// GPS
	constexpr double GPS_NOISE_SIGMA = 2.0;         // GPS noise standard deviation in meters
	constexpr int GPS_MIN_SATELLITES = 4;           // Minimum satellites for fix
	constexpr int GPS_MAX_SATELLITES = 14;          // Maximum visible satellites

	// IMU
	constexpr double IMU_NOISE_SIGMA = 0.1;         // IMU noise standard deviation in radians
	constexpr double IMU_TEMP_NOMINAL = 45.0;       // Nominal IMU temperature in Celsius

	// Vision
	constexpr double VISION_OBSTACLE_PROBABILITY = 0.20;  // Probability of vision detecting obstacle

	// ========== Performance Monitoring ==========
	constexpr int PERF_SAMPLE_LIMIT = 1000;         // Maximum performance samples to store
	constexpr double SIMULATION_TIMESTEP = 0.1;     // Default simulation timestep in seconds
	constexpr int DEFAULT_MAX_ITERATIONS = 100;     // Default number of simulation iterations

	// ========== Dashboard Update Rates ==========
	constexpr int DASHBOARD_MAX_SENSOR_ENTRIES = 5; // Maximum sensor readings to display
	constexpr double DASHBOARD_UPDATE_HZ = 10.0;    // Dashboard update frequency

	// ========== Operating Modes ==========
	enum class OperatingMode {
		ECO,         // Energy efficient mode (reduced speed, gentle acceleration)
		NORMAL,      // Balanced performance
		SPORT,       // Maximum performance (fast acceleration, high speed)
		PRECISION    // High precision navigation (slow, accurate positioning)
	};

	// Mode-specific parameters
	struct ModeProfile {
		double maxSpeedMultiplier;
		double accelerationMultiplier;
		double powerConsumptionMultiplier;
		const char* name;
	};

	constexpr ModeProfile MODE_PROFILES[] = {
		{0.5, 0.5, 0.6, "ECO"},         // Slower, gentle, 60% power
		{1.0, 1.0, 1.0, "NORMAL"},      // Standard operation
		{1.0, 2.0, 1.5, "SPORT"},       // Fast accel, 50% more power
		{0.3, 0.3, 0.7, "PRECISION"}    // Very slow and precise
	};
}