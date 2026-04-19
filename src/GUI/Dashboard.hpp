#pragma once

#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <iomanip>
#include <cmath>

class Dashboard {
private:
    struct TelemetryData {
        double batteryLevel;
        double batteryPercentage;
        double currentSpeed;
        double targetSpeed;
        double positionX;
        double positionY;
        double heading;
        int obstaclesDetected;
        int frameCount;
        double avgProcessingTime;
        double temperature;
        double voltage;
        std::string systemStatus;
        std::string missionStatus;
        std::vector<std::string> sensorReadings;
        std::map<std::string, double> performanceMetrics;

        // New features for robotics
        std::vector<double> speedHistory;  // Speed history for trend visualization
        double acceleration;                // Current acceleration (m/s^2)
        double timeToCollision;            // Estimated time to collision (seconds)
        double closestObstacle;            // Distance to closest obstacle (meters)
    };

    TelemetryData data;
    int width;
    int height;
    bool colorEnabled;

public:
    Dashboard(int w = 120, int h = 40);

    void updateTelemetry(const TelemetryData& newData);
    void updateBattery(double level, double percentage);
    void updateSpeed(double current, double target);
    void updatePosition(double x, double y, double heading);
    void updateObstacles(int count);
    void updateSystemStatus(const std::string& status);
    void updateMissionStatus(const std::string& status);
    void updateTemperature(double temp);
    void updateVoltage(double volt);
    void addSensorReading(const std::string& reading);
    void addPerformanceMetric(const std::string& name, double value);

    // New robotics-specific updates
    void updateAcceleration(double accel);
    void updateTimeToCollision(double ttc, double obstacleDistance);
    void addSpeedToHistory(double speed);

    void render() const;
    void renderHeader() const;
    void renderBatteryBar() const;
    void renderSpeedometer() const;
    void renderMap() const;
    void renderTelemetry() const;
    void renderSensorData() const;
    void renderPerformanceMetrics() const;
    void renderSpeedTrend() const;          // New: Speed history visualization
    void renderAcceleration() const;        // New: Acceleration metrics
    void renderCollisionWarning() const;    // New: Time-to-collision warning
    void renderFooter() const;
    void renderInteractiveControls(bool isPaused, bool isInteractive) const;

    void clear() const;

private:
    std::string createProgressBar(double percentage, int barWidth, char fillChar = '=', char emptyChar = '-') const;
    std::string createBox(const std::string& title, const std::vector<std::string>& content, int boxWidth) const;
    std::string getColorCode(const std::string& colorName) const;
    std::string resetColor() const;
};
