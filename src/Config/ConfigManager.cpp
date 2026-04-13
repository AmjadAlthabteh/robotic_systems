#include "ConfigManager.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

SimulationConfig ConfigManager::loadFromFile(const std::string& filename) {
    SimulationConfig config = getDefaultConfig();
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "\033[1;33mWarning: Could not open config file '" << filename
                  << "'. Using default configuration.\033[0m\n";
        return config;
    }

    std::string line;
    std::string currentSection;

    while (std::getline(file, line)) {
        line = trim(line);

        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }

        // Check for section headers
        if (line[0] == '[' && line.back() == ']') {
            currentSection = line.substr(1, line.length() - 2);
            continue;
        }

        // Parse key-value pairs
        auto [key, value] = parseLine(line);
        if (key.empty()) continue;

        try {
            // Simulation parameters
            if (key == "maxIterations") config.maxIterations = std::stoi(value);
            else if (key == "timeStep") config.timeStep = std::stod(value);
            else if (key == "interactiveMode") config.interactiveMode = (value == "true" || value == "1");

            // Initial state
            else if (key == "initialX") config.initialX = std::stod(value);
            else if (key == "initialY") config.initialY = std::stod(value);
            else if (key == "initialHeading") config.initialHeading = std::stod(value);

            // PID gains
            else if (key == "pidKp") config.pidKp = std::stod(value);
            else if (key == "pidKi") config.pidKi = std::stod(value);
            else if (key == "pidKd") config.pidKd = std::stod(value);

            // Navigation
            else if (key == "targetSpeed") config.targetSpeed = std::stod(value);
            else if (key == "waypointTolerance") config.waypointTolerance = std::stod(value);

            // Sensor noise
            else if (key == "gpsNoiseSigma") config.gpsNoiseSigma = std::stod(value);
            else if (key == "imuNoiseSigma") config.imuNoiseSigma = std::stod(value);

            // Performance
            else if (key == "enableLogging") config.enableLogging = (value == "true" || value == "1");
            else if (key == "enableTelemetry") config.enableTelemetry = (value == "true" || value == "1");
            else if (key == "logLevel") config.logLevel = value;

            // Waypoints (format: "x,y")
            else if (key == "waypoint") {
                size_t commaPos = value.find(',');
                if (commaPos != std::string::npos) {
                    double x = std::stod(value.substr(0, commaPos));
                    double y = std::stod(value.substr(commaPos + 1));
                    config.waypoints.emplace_back(x, y);
                }
            }
        } catch (const std::exception& e) {
            std::cerr << "\033[1;31mError parsing config line: " << line
                      << " (" << e.what() << ")\033[0m\n";
        }
    }

    file.close();
    std::cout << "\033[1;32mConfiguration loaded from '" << filename << "'\033[0m\n";
    return config;
}

bool ConfigManager::saveToFile(const std::string& filename, const SimulationConfig& config) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "\033[1;31mError: Could not create config file '" << filename << "'\033[0m\n";
        return false;
    }

    file << "# Advanced Autonomous Robotics Platform Configuration\n";
    file << "# Edit these values to customize simulation behavior\n\n";

    file << "[Simulation]\n";
    file << "maxIterations = " << config.maxIterations << "\n";
    file << "timeStep = " << config.timeStep << "\n";
    file << "interactiveMode = " << (config.interactiveMode ? "true" : "false") << "\n\n";

    file << "[InitialState]\n";
    file << "initialX = " << config.initialX << "\n";
    file << "initialY = " << config.initialY << "\n";
    file << "initialHeading = " << config.initialHeading << "\n\n";

    file << "[PIDController]\n";
    file << "pidKp = " << config.pidKp << "\n";
    file << "pidKi = " << config.pidKi << "\n";
    file << "pidKd = " << config.pidKd << "\n\n";

    file << "[Navigation]\n";
    file << "targetSpeed = " << config.targetSpeed << "\n";
    file << "waypointTolerance = " << config.waypointTolerance << "\n\n";

    file << "[Sensors]\n";
    file << "gpsNoiseSigma = " << config.gpsNoiseSigma << "\n";
    file << "imuNoiseSigma = " << config.imuNoiseSigma << "\n\n";

    file << "[Performance]\n";
    file << "enableLogging = " << (config.enableLogging ? "true" : "false") << "\n";
    file << "enableTelemetry = " << (config.enableTelemetry ? "true" : "false") << "\n";
    file << "logLevel = " << config.logLevel << "\n\n";

    file << "[Waypoints]\n";
    file << "# Format: waypoint = x,y\n";
    for (const auto& [x, y] : config.waypoints) {
        file << "waypoint = " << x << "," << y << "\n";
    }

    file.close();
    std::cout << "\033[1;32mConfiguration saved to '" << filename << "'\033[0m\n";
    return true;
}

bool ConfigManager::createDefaultConfig(const std::string& filename) {
    return saveToFile(filename, getDefaultConfig());
}

SimulationConfig ConfigManager::getDefaultConfig() {
    SimulationConfig config;
    // Add some default waypoints for a simple patrol pattern
    config.waypoints = {
        {10.0, 10.0},
        {10.0, -10.0},
        {-10.0, -10.0},
        {-10.0, 10.0}
    };
    return config;
}

std::string ConfigManager::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, last - first + 1);
}

std::pair<std::string, std::string> ConfigManager::parseLine(const std::string& line) {
    size_t equalPos = line.find('=');
    if (equalPos == std::string::npos) {
        return {"", ""};
    }

    std::string key = trim(line.substr(0, equalPos));
    std::string value = trim(line.substr(equalPos + 1));

    return {key, value};
}
