#include <iostream>
#include <ctime>
#include <chrono>
#include <thread>
#include <cmath>
#include "src/Core/Robot.hpp"
#include "src/GUI/Dashboard.hpp"
#include "src/Utils/Logger.hpp"
#include "src/Systems/RobotSpecs.hpp"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void printBanner() {
    std::cout << "\n";
    std::cout << "  ██████╗  ██████╗ ██████╗  ██████╗ ████████╗██╗ ██████╗███╗   ██╗\n";
    std::cout << "  ██╔══██╗██╔═══██╗██╔══██╗██╔═══██╗╚══██╔══╝██║██╔════╝████╗  ██║\n";
    std::cout << "  ██████╔╝██║   ██║██████╔╝██║   ██║   ██║   ██║██║     ██╔██╗ ██║\n";
    std::cout << "  ██╔══██╗██║   ██║██╔══██╗██║   ██║   ██║   ██║██║     ██║╚██╗██║\n";
    std::cout << "  ██║  ██║╚██████╔╝██████╔╝╚██████╔╝   ██║   ██║╚██████╗██║ ╚████║\n";
    std::cout << "  ╚═╝  ╚═╝ ╚═════╝ ╚═════╝  ╚═════╝    ╚═╝   ╚═╝ ╚═════╝╚═╝  ╚═══╝\n";
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "  ║    ADVANCED AUTONOMOUS ROBOTICS CONTROL SYSTEM v2.0          ║\n";
    std::cout << "  ║    Powered by AI-Enhanced Navigation & Control               ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════════════════╝\n";
    std::cout << "\n";
}

void printSystemSpecs() {
    std::cout << "\033[36m";  // Cyan
    std::cout << "┌─────────────────────────────────────────────────────────────┐\n";
    std::cout << "│                    SYSTEM SPECIFICATIONS                    │\n";
    std::cout << "├─────────────────────────────────────────────────────────────┤\n";
    std::cout << "│  Platform:        WheelBot 4WD Autonomous Robot             │\n";
    std::cout << "│  Weight:          " << RobotSpecs::WEIGHT << " kg                                        │\n";
    std::cout << "│  Max Speed:       " << RobotSpecs::MAX_SPEED << " m/s                                      │\n";
    std::cout << "│  Max Torque:      " << RobotSpecs::MAX_TORQUE << " N·m (per wheel)                      │\n";
    std::cout << "│  Battery:         " << RobotSpecs::BATTERY_CAP_KWH << " kWh (" << RobotSpecs::BATTERY_AMP_HOUR << "Ah)                         │\n";
    std::cout << "│  Drive System:    4-Wheel Independent Drive                 │\n";
    std::cout << "│                                                             │\n";
    std::cout << "│  Sensors:                                                   │\n";
    std::cout << "│    • IMU (9-axis: Accel, Gyro, Mag)                        │\n";
    std::cout << "│    • GPS (RTK-capable, <2m accuracy)                       │\n";
    std::cout << "│    • LIDAR (360°, 30m range, 360 points)                   │\n";
    std::cout << "│    • Depth Vision Camera                                    │\n";
    std::cout << "│                                                             │\n";
    std::cout << "│  Control Systems:                                           │\n";
    std::cout << "│    • PID Speed Controller                                   │\n";
    std::cout << "│    • PID Heading Controller                                 │\n";
    std::cout << "│    • A* Path Planning                                       │\n";
    std::cout << "│    • Pure Pursuit Navigation                                │\n";
    std::cout << "│    • Mission Control System                                 │\n";
    std::cout << "└─────────────────────────────────────────────────────────────┘\n";
    std::cout << "\033[0m";  // Reset
}

int main() {
    // Seed random number generator
    std::srand(static_cast<unsigned>(time(nullptr)));

    // Print banner
    printBanner();

    // Initialize logger
    Logger::getInstance().initialize("logs");
    Logger::getInstance().setMinLevel(LogLevel::INFO);
    LOG_INFO("========================================");
    LOG_INFO("Advanced Robotics System Starting...");
    LOG_INFO("========================================");

    // Print system specifications
    printSystemSpecs();

    // Initialize dashboard
    Dashboard dashboard(120, 40);
    LOG_INFO("Dashboard initialized");

    std::cout << "\n\033[32mInitializing robot systems...\033[0m\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    // Create and initialize robot
    Robot robot;
    robot.initialize();

    std::cout << "\033[32m✓ All systems operational\033[0m\n";
    std::cout << "\033[33mStarting simulation...\033[0m\n\n";

    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Simulation parameters
    const int maxIterations = 100;
    const double timeStep = 0.1;  // 100ms per step
    int iteration = 0;

    LOG_INFO("Starting main simulation loop");

    // Main simulation loop
    while (iteration < maxIterations) {
        auto frameStart = std::chrono::steady_clock::now();

        // Update robot
        robot.update(timeStep);

        // Update dashboard
        dashboard.updateBattery(robot.getBatteryLevel(), robot.getBatteryPercentage());
        dashboard.updateSpeed(robot.getCurrentSpeed(), 1.5);
        dashboard.updatePosition(robot.getPositionX(), robot.getPositionY(), robot.getHeading() * 180.0 / M_PI);
        dashboard.updateObstacles(robot.getObstaclesDetected());
        dashboard.updateSystemStatus("OPERATIONAL");
        dashboard.updateMissionStatus(robot.getMissionStateName());
        dashboard.updateTemperature(robot.getTemperature());
        dashboard.updateVoltage(robot.getVoltage());

        // Add sensor readings
        IMUData imuData = robot.getIMUData();
        GPSData gpsData = robot.getGPSData();

        std::string imuReading = "IMU: Accel(" +
            std::to_string(imuData.acceleration[0]).substr(0, 5) + ", " +
            std::to_string(imuData.acceleration[1]).substr(0, 5) + ", " +
            std::to_string(imuData.acceleration[2]).substr(0, 5) + ") m/s²";
        dashboard.addSensorReading(imuReading);

        std::string gpsReading = "GPS: " + std::to_string(gpsData.satellites) +
            " sats, HDOP: " + std::to_string(gpsData.hdop).substr(0, 4);
        dashboard.addSensorReading(gpsReading);

        // Add performance metrics
        auto& perfMon = robot.getPerformanceMonitor();
        auto averages = perfMon.getAllAverages();
        for (const auto& metric : averages) {
            dashboard.addPerformanceMetric(metric.first, metric.second);
        }

        // Render dashboard
        dashboard.render();

        // Frame timing
        auto frameEnd = std::chrono::steady_clock::now();
        auto frameDuration = std::chrono::duration_cast<std::chrono::milliseconds>(frameEnd - frameStart);

        // Sleep to maintain consistent frame rate (10 Hz)
        int sleepTime = 100 - frameDuration.count();
        if (sleepTime > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(sleepTime));
        }

        iteration++;

        // Emergency stop if battery too low
        if (robot.getBatteryPercentage() < 5.0) {
            LOG_CRITICAL("Battery critically low! Emergency stop!");
            dashboard.updateSystemStatus("EMERGENCY STOP");
            dashboard.render();
            break;
        }
    }

    // Final status
    std::cout << "\n\n";
    LOG_INFO("Simulation completed");
    LOG_INFO("Generating final reports...");

    robot.status();
    robot.getPerformanceMonitor().printReport();

    std::cout << "\n\033[32m╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    std::cout << "\033[32m║           SIMULATION COMPLETED SUCCESSFULLY                  ║\033[0m\n";
    std::cout << "\033[32m╚══════════════════════════════════════════════════════════════╝\033[0m\n";

    LOG_INFO("System shutdown complete");
    Logger::getInstance().flush();

    return 0;
}
