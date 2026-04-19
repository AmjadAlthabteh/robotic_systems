#include "Dashboard.hpp"
#include <iostream>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

Dashboard::Dashboard(int w, int h) : width(w), height(h), colorEnabled(true) {
    data.batteryLevel = 0.0;
    data.batteryPercentage = 100.0;
    data.currentSpeed = 0.0;
    data.targetSpeed = 0.0;
    data.positionX = 0.0;
    data.positionY = 0.0;
    data.heading = 0.0;
    data.obstaclesDetected = 0;
    data.frameCount = 0;
    data.avgProcessingTime = 0.0;
    data.temperature = 25.0;
    data.voltage = 12.0;
    data.systemStatus = "INITIALIZING";
    data.missionStatus = "STANDBY";
    data.acceleration = 0.0;
    data.timeToCollision = 999.0;
    data.closestObstacle = 100.0;

#ifdef _WIN32
    // Enable ANSI escape codes on Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(hOut, dwMode);
#endif
}

void Dashboard::updateTelemetry(const TelemetryData& newData) {
    data = newData;
}

void Dashboard::updateBattery(double level, double percentage) {
    data.batteryLevel = level;
    data.batteryPercentage = percentage;
}

void Dashboard::updateSpeed(double current, double target) {
    data.currentSpeed = current;
    data.targetSpeed = target;
}

void Dashboard::updatePosition(double x, double y, double heading) {
    data.positionX = x;
    data.positionY = y;
    data.heading = heading;
}

void Dashboard::updateObstacles(int count) {
    data.obstaclesDetected = count;
}

void Dashboard::updateSystemStatus(const std::string& status) {
    data.systemStatus = status;
}

void Dashboard::updateMissionStatus(const std::string& status) {
    data.missionStatus = status;
}

void Dashboard::updateTemperature(double temp) {
    data.temperature = temp;
}

void Dashboard::updateVoltage(double volt) {
    data.voltage = volt;
}

void Dashboard::addSensorReading(const std::string& reading) {
    data.sensorReadings.push_back(reading);
    if (data.sensorReadings.size() > 5) {
        data.sensorReadings.erase(data.sensorReadings.begin());
    }
}

void Dashboard::addPerformanceMetric(const std::string& name, double value) {
    data.performanceMetrics[name] = value;
}

void Dashboard::updateAcceleration(double accel) {
    data.acceleration = accel;
}

void Dashboard::updateTimeToCollision(double ttc, double obstacleDistance) {
    data.timeToCollision = ttc;
    data.closestObstacle = obstacleDistance;
}

void Dashboard::addSpeedToHistory(double speed) {
    data.speedHistory.push_back(speed);
    // Keep only last 50 readings for trend display
    if (data.speedHistory.size() > 50) {
        data.speedHistory.erase(data.speedHistory.begin());
    }
}

void Dashboard::clear() const {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

std::string Dashboard::createProgressBar(double percentage, int barWidth, char fillChar, char emptyChar) const {
    int filled = static_cast<int>((percentage / 100.0) * barWidth);
    filled = (std::max)(0, (std::min)(barWidth, filled));

    std::string bar = "[";
    for (int i = 0; i < barWidth; ++i) {
        if (i < filled) {
            bar += fillChar;
        } else {
            bar += emptyChar;
        }
    }
    bar += "]";
    return bar;
}

std::string Dashboard::createBox(const std::string& title, const std::vector<std::string>& content, int boxWidth) const {
    std::stringstream ss;

    // Top border
    ss << "╔";
    for (int i = 0; i < boxWidth - 2; ++i) ss << "═";
    ss << "╗\n";

    // Title
    if (!title.empty()) {
        ss << "║ " << std::left << std::setw(boxWidth - 4) << title << " ║\n";
        ss << "╠";
        for (int i = 0; i < boxWidth - 2; ++i) ss << "═";
        ss << "╣\n";
    }

    // Content
    for (const auto& line : content) {
        ss << "║ " << std::left << std::setw(boxWidth - 4) << line << " ║\n";
    }

    // Bottom border
    ss << "╚";
    for (int i = 0; i < boxWidth - 2; ++i) ss << "═";
    ss << "╝\n";

    return ss.str();
}

std::string Dashboard::getColorCode(const std::string& colorName) const {
    if (!colorEnabled) return "";

    if (colorName == "red") return "\033[31m";
    if (colorName == "green") return "\033[32m";
    if (colorName == "yellow") return "\033[33m";
    if (colorName == "blue") return "\033[34m";
    if (colorName == "magenta") return "\033[35m";
    if (colorName == "cyan") return "\033[36m";
    if (colorName == "white") return "\033[37m";
    if (colorName == "bright_green") return "\033[92m";
    if (colorName == "bright_yellow") return "\033[93m";
    if (colorName == "bright_blue") return "\033[94m";
    if (colorName == "bright_cyan") return "\033[96m";
    return "";
}

std::string Dashboard::resetColor() const {
    return colorEnabled ? "\033[0m" : "";
}

void Dashboard::render() const {
    clear();
    renderHeader();
    renderBatteryBar();
    renderSpeedometer();
    renderAcceleration();
    renderSpeedTrend();
    renderMap();
    renderCollisionWarning();
    renderTelemetry();
    renderSensorData();
    renderPerformanceMetrics();
    renderFooter();
    std::cout << std::flush;
}

void Dashboard::renderHeader() const {
    std::cout << getColorCode("bright_cyan");
    std::cout << "╔";
    for (int i = 0; i < width - 2; ++i) std::cout << "═";
    std::cout << "╗\n";

    std::string title = "🤖 ADVANCED ROBOTICS CONTROL SYSTEM v2.0";
    int padding = (width - title.length() - 2) / 2;
    std::cout << "║";
    for (int i = 0; i < padding; ++i) std::cout << " ";
    std::cout << title;
    for (int i = 0; i < width - padding - title.length() - 2; ++i) std::cout << " ";
    std::cout << "║\n";

    std::cout << "╚";
    for (int i = 0; i < width - 2; ++i) std::cout << "═";
    std::cout << "╝\n";
    std::cout << resetColor();
    std::cout << "\n";
}

void Dashboard::renderBatteryBar() const {
    std::cout << getColorCode("bright_yellow") << "POWER MANAGEMENT:" << resetColor() << "\n";

    std::string batteryColor;
    if (data.batteryPercentage > 50) batteryColor = "green";
    else if (data.batteryPercentage > 20) batteryColor = "yellow";
    else batteryColor = "red";

    std::cout << "  Battery: " << getColorCode(batteryColor)
              << createProgressBar(data.batteryPercentage, 50, '#', '-')
              << " " << std::fixed << std::setprecision(1) << data.batteryPercentage << "% "
              << "(" << data.batteryLevel << " kWh)" << resetColor() << "\n";

    std::cout << "  Voltage: " << getColorCode("cyan") << data.voltage << "V" << resetColor()
              << "  Temperature: " << getColorCode("cyan") << data.temperature << "°C" << resetColor() << "\n\n";
}

void Dashboard::renderSpeedometer() const {
    std::cout << getColorCode("bright_yellow") << "MOTION CONTROL:" << resetColor() << "\n";

    std::cout << "  Current Speed: " << getColorCode("green") << std::fixed << std::setprecision(2)
              << data.currentSpeed << " m/s" << resetColor() << "\n";
    std::cout << "  Target Speed:  " << getColorCode("cyan") << std::fixed << std::setprecision(2)
              << data.targetSpeed << " m/s" << resetColor() << "\n";

    double speedPercentage = (data.currentSpeed / 2.0) * 100.0;
    std::cout << "  Speed Bar: " << createProgressBar(speedPercentage, 50, '>', '-') << "\n\n";
}

void Dashboard::renderMap() const {
    std::cout << getColorCode("bright_yellow") << "NAVIGATION:" << resetColor() << "\n";

    std::cout << "  Position: (" << getColorCode("cyan") << std::fixed << std::setprecision(2)
              << data.positionX << ", " << data.positionY << resetColor() << ")\n";
    std::cout << "  Heading:  " << getColorCode("cyan") << std::fixed << std::setprecision(1)
              << data.heading << "°" << resetColor() << "\n";
    std::cout << "  Obstacles Detected: " << getColorCode("red") << data.obstaclesDetected << resetColor() << "\n\n";
}

void Dashboard::renderTelemetry() const {
    std::cout << getColorCode("bright_yellow") << "SYSTEM STATUS:" << resetColor() << "\n";

    std::string statusColor = (data.systemStatus == "OPERATIONAL") ? "green" :
                              (data.systemStatus == "WARNING") ? "yellow" : "red";
    std::cout << "  System:  " << getColorCode(statusColor) << data.systemStatus << resetColor() << "\n";

    std::string missionColor = (data.missionStatus == "ACTIVE") ? "green" :
                               (data.missionStatus == "STANDBY") ? "yellow" : "cyan";
    std::cout << "  Mission: " << getColorCode(missionColor) << data.missionStatus << resetColor() << "\n";
    std::cout << "  Frame:   " << getColorCode("cyan") << data.frameCount << resetColor() << "\n\n";
}

void Dashboard::renderSensorData() const {
    if (data.sensorReadings.empty()) return;

    std::cout << getColorCode("bright_yellow") << "SENSOR READINGS:" << resetColor() << "\n";
    for (const auto& reading : data.sensorReadings) {
        std::cout << "  • " << reading << "\n";
    }
    std::cout << "\n";
}

void Dashboard::renderPerformanceMetrics() const {
    if (data.performanceMetrics.empty()) return;

    std::cout << getColorCode("bright_yellow") << "PERFORMANCE METRICS:" << resetColor() << "\n";
    for (const auto& metric : data.performanceMetrics) {
        const std::string& name = metric.first;
        const double& value = metric.second;
        std::cout << "  " << std::left << std::setw(30) << name << ": "
                  << getColorCode("cyan") << std::fixed << std::setprecision(3)
                  << value << resetColor() << "\n";
    }
    std::cout << "\n";
}

void Dashboard::renderAcceleration() const {
    std::cout << getColorCode("bright_yellow") << "ACCELERATION METRICS:" << resetColor() << "\n";

    std::string accelColor;
    std::string accelLabel;
    if (data.acceleration > 0.5) {
        accelColor = "green";
        accelLabel = "ACCELERATING";
    } else if (data.acceleration < -0.5) {
        accelColor = "red";
        accelLabel = "BRAKING";
    } else {
        accelColor = "cyan";
        accelLabel = "STEADY";
    }

    std::cout << "  Current Acceleration: " << getColorCode(accelColor) << std::fixed << std::setprecision(3)
              << data.acceleration << " m/s²" << resetColor() << " [" << getColorCode(accelColor)
              << accelLabel << resetColor() << "]\n";

    // Visual acceleration bar
    double accelPercentage = ((data.acceleration + 3.0) / 6.0) * 100.0;  // Scale -3 to +3 m/s²
    accelPercentage = std::max(0.0, std::min(100.0, accelPercentage));
    std::cout << "  Accel Bar: " << createProgressBar(accelPercentage, 50, '▶', '─') << "\n\n";
}

void Dashboard::renderSpeedTrend() const {
    if (data.speedHistory.size() < 5) return;

    std::cout << getColorCode("bright_yellow") << "SPEED TREND (Last 50 Readings):" << resetColor() << "\n";

    // Create ASCII graph
    const int graphHeight = 6;
    const int graphWidth = 50;

    // Find min and max for scaling
    double minSpeed = *std::min_element(data.speedHistory.begin(), data.speedHistory.end());
    double maxSpeed = *std::max_element(data.speedHistory.begin(), data.speedHistory.end());
    if (maxSpeed - minSpeed < 0.1) maxSpeed = minSpeed + 0.1;  // Avoid division by zero

    // Draw graph from top to bottom
    for (int row = graphHeight - 1; row >= 0; --row) {
        std::cout << "  ";
        double threshold = minSpeed + (maxSpeed - minSpeed) * row / (graphHeight - 1);

        for (size_t i = 0; i < data.speedHistory.size() && i < graphWidth; ++i) {
            if (data.speedHistory[i] >= threshold) {
                if (data.speedHistory[i] > 1.5) {
                    std::cout << getColorCode("green") << "█" << resetColor();
                } else if (data.speedHistory[i] > 0.5) {
                    std::cout << getColorCode("yellow") << "█" << resetColor();
                } else {
                    std::cout << getColorCode("cyan") << "█" << resetColor();
                }
            } else {
                std::cout << " ";
            }
        }
        if (row == graphHeight - 1) {
            std::cout << "  " << std::fixed << std::setprecision(1) << maxSpeed << " m/s";
        } else if (row == 0) {
            std::cout << "  " << std::fixed << std::setprecision(1) << minSpeed << " m/s";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void Dashboard::renderCollisionWarning() const {
    std::cout << getColorCode("bright_yellow") << "COLLISION AVOIDANCE SYSTEM:" << resetColor() << "\n";

    std::string ttcColor;
    std::string warningLevel;

    if (data.timeToCollision < 2.0 && data.closestObstacle < 5.0) {
        ttcColor = "red";
        warningLevel = "⚠ CRITICAL WARNING";
    } else if (data.timeToCollision < 5.0 && data.closestObstacle < 10.0) {
        ttcColor = "yellow";
        warningLevel = "⚡ CAUTION";
    } else {
        ttcColor = "green";
        warningLevel = "✓ SAFE";
    }

    std::cout << "  Closest Obstacle: " << getColorCode(ttcColor) << std::fixed << std::setprecision(2)
              << data.closestObstacle << "m" << resetColor() << "\n";

    if (data.closestObstacle < 50.0 && data.currentSpeed > 0.1) {
        std::cout << "  Time To Collision: " << getColorCode(ttcColor) << std::fixed << std::setprecision(1)
                  << data.timeToCollision << "s" << resetColor() << "\n";
        std::cout << "  Status: " << getColorCode(ttcColor) << warningLevel << resetColor() << "\n";

        // Visual warning bar
        double safetyPercentage = std::min(100.0, (data.closestObstacle / 10.0) * 100.0);
        std::cout << "  Safety Margin: " << createProgressBar(safetyPercentage, 50, '▓', '░') << "\n";
    } else {
        std::cout << "  Status: " << getColorCode("green") << "✓ NO IMMINENT COLLISION" << resetColor() << "\n";
    }
    std::cout << "\n";
}

void Dashboard::renderFooter() const {
    std::cout << getColorCode("bright_cyan");
    std::cout << "╔";
    for (int i = 0; i < width - 2; ++i) std::cout << "═";
    std::cout << "╗\n";
    std::cout << "║ System Active - Use keyboard controls below or press CTRL+C to exit                                                       ║\n";
    std::cout << "╚";
    for (int i = 0; i < width - 2; ++i) std::cout << "═";
    std::cout << "╝\n";
    std::cout << resetColor();
}

void Dashboard::renderInteractiveControls(bool isPaused, bool isInteractive) const {
    if (!isInteractive) return;

    std::cout << "\n" << getColorCode("bright_yellow") << "INTERACTIVE CONTROLS:" << resetColor() << "\n";
    std::cout << "  " << getColorCode("cyan") << "[P]" << resetColor() << " Pause/Resume  ";
    std::cout << getColorCode("cyan") << "[+]" << resetColor() << " Speed Up  ";
    std::cout << getColorCode("cyan") << "[-]" << resetColor() << " Slow Down  ";
    std::cout << getColorCode("cyan") << "[S]" << resetColor() << " Stop  ";
    std::cout << getColorCode("cyan") << "[Q]" << resetColor() << " Quit\n";
    std::cout << "  " << getColorCode("cyan") << "[W]" << resetColor() << " Add Waypoint  ";
    std::cout << getColorCode("cyan") << "[R]" << resetColor() << " Reset  ";
    std::cout << getColorCode("cyan") << "[H]" << resetColor() << " Help  ";
    std::cout << getColorCode("cyan") << "[C]" << resetColor() << " Clear\n";

    if (isPaused) {
        std::cout << "\n  " << getColorCode("yellow") << "⏸  PAUSED - Press [P] to resume" << resetColor() << "\n";
    } else {
        std::cout << "\n  " << getColorCode("green") << "▶  RUNNING" << resetColor() << "\n";
    }
    std::cout << "\n";
}
