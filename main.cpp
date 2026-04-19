#include <iostream>
#include <ctime>
#include <chrono>
#include <thread>
#include <cmath>
#include <string>
#include <cstring>
#include "src/Core/Robot.hpp"
#include "src/GUI/Dashboard.hpp"
#include "src/Utils/Logger.hpp"
#include "src/Utils/InputHandler.hpp"
#include "src/Config/ConfigManager.hpp"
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

void printHelp(const char* programName) {
    std::cout << "\n\033[1;36mUSAGE:\033[0m\n";
    std::cout << "  " << programName << " [OPTIONS]\n\n";
    std::cout << "\033[1;36mOPTIONS:\033[0m\n";
    std::cout << "  --config <file>       Load configuration from file\n";
    std::cout << "  --create-config <file> Create default configuration file\n";
    std::cout << "  --iterations <n>      Number of simulation iterations (default: 100)\n";
    std::cout << "  --speed <m/s>         Target speed in m/s (default: 1.0)\n";
    std::cout << "  --interactive         Enable interactive keyboard controls (default: on)\n";
    std::cout << "  --no-interactive      Disable interactive mode\n";
    std::cout << "  --log-level <level>   Set log level: DEBUG, INFO, WARNING, ERROR, CRITICAL\n";
    std::cout << "  --help                Display this help message\n\n";
    std::cout << "\033[1;36mEXAMPLES:\033[0m\n";
    std::cout << "  " << programName << " --config mission1.cfg\n";
    std::cout << "  " << programName << " --iterations 200 --speed 1.5\n";
    std::cout << "  " << programName << " --create-config default.cfg\n";
    std::cout << "  " << programName << " --interactive --log-level DEBUG\n\n";
}

int main(int argc, char* argv[]) {
    // Seed random number generator
    std::srand(static_cast<unsigned>(time(nullptr)));

    // Parse command-line arguments
    std::string configFile = "";
    std::string createConfigFile = "";
    SimulationConfig config = ConfigManager::getDefaultConfig();
    bool showHelp = false;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            showHelp = true;
        } else if (arg == "--config" && i + 1 < argc) {
            configFile = argv[++i];
        } else if (arg == "--create-config" && i + 1 < argc) {
            createConfigFile = argv[++i];
        } else if (arg == "--iterations" && i + 1 < argc) {
            config.maxIterations = std::atoi(argv[++i]);
        } else if (arg == "--speed" && i + 1 < argc) {
            config.targetSpeed = std::atof(argv[++i]);
        } else if (arg == "--interactive") {
            config.interactiveMode = true;
        } else if (arg == "--no-interactive") {
            config.interactiveMode = false;
        } else if (arg == "--log-level" && i + 1 < argc) {
            config.logLevel = argv[++i];
        }
    }

    // Handle --create-config
    if (!createConfigFile.empty()) {
        printBanner();
        if (ConfigManager::createDefaultConfig(createConfigFile)) {
            std::cout << "\033[1;32m✓ Default configuration file created successfully!\033[0m\n";
            std::cout << "  Edit '" << createConfigFile << "' to customize your simulation.\n";
            std::cout << "  Run with: " << argv[0] << " --config " << createConfigFile << "\n\n";
        } else {
            std::cerr << "\033[1;31m✗ Failed to create configuration file.\033[0m\n";
            return 1;
        }
        return 0;
    }

    // Handle --help
    if (showHelp) {
        printBanner();
        printHelp(argv[0]);
        return 0;
    }

    // Load configuration from file if specified
    if (!configFile.empty()) {
        config = ConfigManager::loadFromFile(configFile);
    }

    // Print banner
    printBanner();

    // Initialize logger
    Logger::getInstance().initialize("logs");

    // Set log level from config
    LogLevel logLevel = LogLevel::INFO;
    if (config.logLevel == "DEBUG") logLevel = LogLevel::DEBUG;
    else if (config.logLevel == "WARNING") logLevel = LogLevel::WARNING;
    else if (config.logLevel == "ERROR") logLevel = LogLevel::ERROR;
    else if (config.logLevel == "CRITICAL") logLevel = LogLevel::CRITICAL;

    Logger::getInstance().setMinLevel(logLevel);
    LOG_INFO("========================================");
    LOG_INFO("Advanced Robotics System Starting...");
    LOG_INFO("========================================");

    // Print system specifications
    printSystemSpecs();

    // Print configuration summary
    std::cout << "\n\033[1;36m┌─────────────────────────────────────────────────────────────┐\033[0m\n";
    std::cout << "\033[1;36m│              SIMULATION CONFIGURATION                       │\033[0m\n";
    std::cout << "\033[1;36m├─────────────────────────────────────────────────────────────┤\033[0m\n";
    std::cout << "\033[1;36m│\033[0m  Iterations:      " << std::setw(3) << config.maxIterations << "                                        \033[1;36m│\033[0m\n";
    std::cout << "\033[1;36m│\033[0m  Target Speed:    " << std::fixed << std::setprecision(1) << config.targetSpeed << " m/s                                    \033[1;36m│\033[0m\n";
    std::cout << "\033[1;36m│\033[0m  Time Step:       " << config.timeStep << " s                                      \033[1;36m│\033[0m\n";
    std::cout << "\033[1;36m│\033[0m  Interactive:     " << (config.interactiveMode ? "Enabled " : "Disabled") << "                                  \033[1;36m│\033[0m\n";
    std::cout << "\033[1;36m│\033[0m  Log Level:       " << std::left << std::setw(8) << config.logLevel << "                                  \033[1;36m│\033[0m\n";
    std::cout << "\033[1;36m│\033[0m  Waypoints:       " << std::setw(3) << config.waypoints.size() << "                                        \033[1;36m│\033[0m\n";
    std::cout << "\033[1;36m└─────────────────────────────────────────────────────────────┘\033[0m\n";

    // Show interactive controls if enabled
    if (config.interactiveMode) {
        InputHandler::showCommands();
    }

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

    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Simulation state variables
    int iteration = 0;
    bool isPaused = false;
    bool shouldQuit = false;
    double currentTargetSpeed = config.targetSpeed;

    LOG_INFO("Starting main simulation loop");

    // Main simulation loop
    while (iteration < config.maxIterations && !shouldQuit) {
        auto frameStart = std::chrono::steady_clock::now();

        // Handle keyboard input in interactive mode
        if (config.interactiveMode && InputHandler::keyPressed()) {
            char key = InputHandler::getKey();

            switch (std::tolower(key)) {
                case 'p':  // Pause/Resume
                    isPaused = !isPaused;
                    LOG_INFO(isPaused ? "Simulation paused" : "Simulation resumed");
                    break;

                case 'q':  // Quit
                    shouldQuit = true;
                    LOG_INFO("User requested quit");
                    break;

                case 'r':  // Reset
                    LOG_INFO("Reset not yet implemented");
                    break;

                case '+':  // Increase speed
                case '=':
                    currentTargetSpeed += 0.1;
                    if (currentTargetSpeed > RobotSpecs::MAX_SPEED) {
                        currentTargetSpeed = RobotSpecs::MAX_SPEED;
                    }
                    LOG_INFO("Target speed increased to " + std::to_string(currentTargetSpeed) + " m/s");
                    break;

                case '-':  // Decrease speed
                case '_':
                    currentTargetSpeed -= 0.1;
                    if (currentTargetSpeed < 0.0) {
                        currentTargetSpeed = 0.0;
                    }
                    LOG_INFO("Target speed decreased to " + std::to_string(currentTargetSpeed) + " m/s");
                    break;

                case 's':  // Emergency stop
                    currentTargetSpeed = 0.0;
                    robot.stop();
                    LOG_WARNING("Emergency stop activated");
                    break;

                case 'w':  // Add waypoint ahead
                    LOG_INFO("Add waypoint feature not yet implemented");
                    break;

                case 'h':  // Help
                    InputHandler::showCommands();
                    break;

                case 'c':  // Clear (refresh display)
                    dashboard.clear();
                    break;

                case 'l':  // Toggle log level
                    LOG_INFO("Log level toggle not yet implemented");
                    break;

                case '1':  // Increase speed Kp
                    robot.adjustSpeedPID(0.1, 0.0, 0.0);
                    break;

                case '2':  // Decrease speed Kp
                    robot.adjustSpeedPID(-0.1, 0.0, 0.0);
                    break;

                case '3':  // Increase speed Ki
                    robot.adjustSpeedPID(0.0, 0.01, 0.0);
                    break;

                case '4':  // Decrease speed Ki
                    robot.adjustSpeedPID(0.0, -0.01, 0.0);
                    break;

                case '5':  // Increase speed Kd
                    robot.adjustSpeedPID(0.0, 0.0, 0.01);
                    break;

                case '6':  // Decrease speed Kd
                    robot.adjustSpeedPID(0.0, 0.0, -0.01);
                    break;

                case '7':  // Increase heading Kp
                    robot.adjustHeadingPID(0.1, 0.0, 0.0);
                    break;

                case '8':  // Decrease heading Kp
                    robot.adjustHeadingPID(-0.1, 0.0, 0.0);
                    break;

                case '9':  // Print current PID values
                    {
                        auto& speedPID = robot.getSpeedController();
                        auto& headingPID = robot.getHeadingController();
                        std::cout << "\n=== PID GAINS ===\n";
                        std::cout << "Speed:   Kp=" << speedPID.getProportionalGain()
                                  << " Ki=" << speedPID.getIntegralGain()
                                  << " Kd=" << speedPID.getDerivativeGain() << "\n";
                        std::cout << "Heading: Kp=" << headingPID.getProportionalGain()
                                  << " Ki=" << headingPID.getIntegralGain()
                                  << " Kd=" << headingPID.getDerivativeGain() << "\n";
                    }
                    break;

                case 't':  // Toggle trajectory recording
                    {
                        auto& recorder = robot.getTrajectoryRecorder();
                        if (recorder.recording()) {
                            robot.stopRecordingTrajectory();
                            std::string filename = "trajectory_" + std::to_string(iteration) + ".csv";
                            if (robot.saveTrajectory(filename)) {
                                LOG_INFO("Trajectory saved to " + filename + " (" + std::to_string(recorder.getPointCount()) + " points)");
                                std::cout << "\n\033[32mTrajectory saved: " << filename << "\033[0m\n";
                            } else {
                                LOG_ERROR("Failed to save trajectory");
                            }
                        } else {
                            robot.startRecordingTrajectory();
                            LOG_INFO("Trajectory recording started");
                            std::cout << "\n\033[32mRecording trajectory...\033[0m\n";
                        }
                    }
                    break;

                case 'x':  // Export trajectory statistics
                    {
                        auto& recorder = robot.getTrajectoryRecorder();
                        if (recorder.getPointCount() > 0) {
                            std::cout << "\n=== TRAJECTORY STATS ===\n";
                            std::cout << "Points: " << recorder.getPointCount() << "\n";
                            std::cout << "Recording: " << (recorder.recording() ? "Active" : "Stopped") << "\n";
                        } else {
                            std::cout << "\n\033[33mNo trajectory data recorded\033[0m\n";
                        }
                    }
                    break;

                case 'm':  // Cycle operating modes
                    {
                        int currentMode = static_cast<int>(robot.getOperatingMode());
                        int nextMode = (currentMode + 1) % 4;
                        robot.setOperatingMode(static_cast<RobotSpecs::OperatingMode>(nextMode));
                        std::cout << "\n\033[32mMode: " << robot.getOperatingModeName() << "\033[0m\n";
                    }
                    break;
            }
        }

        // Update robot only if not paused
        if (!isPaused) {
            robot.update(config.timeStep);
            iteration++;
        }

        // Update dashboard
        dashboard.updateBattery(robot.getBatteryLevel(), robot.getBatteryPercentage());
        dashboard.updateSpeed(robot.getCurrentSpeed(), robot.getSafetySpeedLimit());
        dashboard.updatePosition(robot.getPositionX(), robot.getPositionY(), robot.getHeading() * 180.0 / M_PI);
        dashboard.updateObstacles(robot.getObstaclesDetected());

        std::string systemStatus = isPaused ? "PAUSED" :
                                  (robot.getClosestObstacle() < 1.0 ? "AVOIDING" : "OPERATIONAL");
        dashboard.updateSystemStatus(systemStatus);
        dashboard.updateMissionStatus(robot.getMissionStateName());
        dashboard.updateTemperature(robot.getTemperature());
        dashboard.updateVoltage(robot.getVoltage());

        // Update new robotics-specific metrics
        dashboard.updateAcceleration(robot.getAcceleration());
        dashboard.updateTimeToCollision(robot.getTimeToCollision(), robot.getClosestObstacle());
        dashboard.addSpeedToHistory(robot.getCurrentSpeed());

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

        // Add system efficiency metrics
        double powerEfficiency = (robot.getCurrentSpeed() > 0.1) ?
            (robot.getCurrentSpeed() / (0.05 + 0.02 * robot.getCurrentSpeed())) * 100.0 : 0.0;
        dashboard.addPerformanceMetric("Power Efficiency", powerEfficiency);

        double navigationEfficiency = pathPlanner.hasActiveWaypoint() ?
            (1.0 - (pathPlanner.getDistanceToWaypoint() / 50.0)) * 100.0 : 100.0;
        dashboard.addPerformanceMetric("Nav Progress", std::max(0.0, navigationEfficiency));

        // Render dashboard
        dashboard.render();

        // Render interactive controls if enabled
        dashboard.renderInteractiveControls(isPaused, config.interactiveMode);

        // Frame timing
        auto frameEnd = std::chrono::steady_clock::now();
        auto frameDuration = std::chrono::duration_cast<std::chrono::milliseconds>(frameEnd - frameStart);

        // Sleep to maintain consistent frame rate (10 Hz)
        int sleepTime = static_cast<int>(config.timeStep * 1000) - static_cast<int>(frameDuration.count());
        if (sleepTime > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(sleepTime));
        }

        // Emergency stop if battery too low
        if (robot.getBatteryPercentage() < RobotSpecs::LOW_BATTERY_THRESHOLD * 100) {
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
