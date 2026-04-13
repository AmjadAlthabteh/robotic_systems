#pragma once
#include <string>
#include <map>
#include <vector>

/**
 * @struct SimulationConfig
 * @brief Configuration parameters for the simulation
 */
struct SimulationConfig {
    // Simulation parameters
    int maxIterations = 100;
    double timeStep = 0.1;  // seconds
    bool interactiveMode = true;

    // Robot initial state
    double initialX = 0.0;
    double initialY = 0.0;
    double initialHeading = 0.0;

    // PID Controller gains
    double pidKp = 1.0;
    double pidKi = 0.1;
    double pidKd = 0.05;

    // Navigation parameters
    double targetSpeed = 1.0;  // m/s
    double waypointTolerance = 0.5;  // meters

    // Sensor noise levels
    double gpsNoiseSigma = 2.0;  // meters
    double imuNoiseSigma = 0.1;  // radians

    // Performance
    bool enableLogging = true;
    bool enableTelemetry = true;
    std::string logLevel = "INFO";

    // Waypoints
    std::vector<std::pair<double, double>> waypoints;
};

/**
 * @class ConfigManager
 * @brief Manages loading and saving configuration from files
 */
class ConfigManager {
public:
    /**
     * @brief Load configuration from file
     * @param filename Path to configuration file
     * @return SimulationConfig structure with loaded values
     */
    static SimulationConfig loadFromFile(const std::string& filename);

    /**
     * @brief Save configuration to file
     * @param filename Path to save configuration
     * @param config Configuration to save
     * @return true if successful, false otherwise
     */
    static bool saveToFile(const std::string& filename, const SimulationConfig& config);

    /**
     * @brief Create default configuration file
     * @param filename Path to create config file
     * @return true if successful, false otherwise
     */
    static bool createDefaultConfig(const std::string& filename);

    /**
     * @brief Get default configuration
     * @return Default SimulationConfig
     */
    static SimulationConfig getDefaultConfig();

private:
    static std::string trim(const std::string& str);
    static std::pair<std::string, std::string> parseLine(const std::string& line);
};
