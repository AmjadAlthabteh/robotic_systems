#pragma once

#include <vector>
#include <random>
#include <unordered_map>

// Cache-aligned for SIMD and better memory access
struct alignas(32) LIDARPoint {
    double angle;      // radians
    double distance;   // meters
    double intensity;  // 0-255
    int gridX;         // Spatial partition X
    int gridY;         // Spatial partition Y
};

struct LIDARScan {
    std::vector<LIDARPoint> points;
    double scanTime;
    int totalPoints;
};

// Spatial hash grid for fast obstacle queries
struct SpatialGrid {
    std::unordered_map<int64_t, std::vector<size_t>> grid;
    double cellSize;

    SpatialGrid(double size = 1.0) : cellSize(size) {}

    int64_t hashCell(int x, int y) const {
        return (static_cast<int64_t>(x) << 32) | (static_cast<int64_t>(y) & 0xFFFFFFFF);
    }

    void clear() { grid.clear(); }

    void insert(int x, int y, size_t pointIndex) {
        grid[hashCell(x, y)].push_back(pointIndex);
    }

    const std::vector<size_t>* query(int x, int y) const {
        auto it = grid.find(hashCell(x, y));
        return (it != grid.end()) ? &it->second : nullptr;
    }
};

class LIDARSensor {
private:
    std::mt19937 rng;
    std::uniform_real_distribution<double> uniformDist;
    std::normal_distribution<double> noiseDist;

    int scanResolution;    // points per scan
    double maxRange;        // meters
    double minRange;        // meters
    double angularRange;    // radians (2*PI for 360°)
    double rangeNoise;      // meters

    LIDARScan currentScan;
    SpatialGrid spatialGrid;  // For fast obstacle queries

public:
    LIDARSensor(int resolution = 360, double maxR = 30.0);

    void performScan(double robotX, double robotY, double robotHeading);
    LIDARScan getScan() const;

    void setResolution(int resolution);
    void setMaxRange(double range);
    void setNoiseLevel(double noise);

    std::vector<double> detectObstacles(double minDistance) const;
    std::vector<double> detectObstaclesInRadius(double robotX, double robotY, double radius) const;

private:
    double simulateDistance(double angle, double x, double y, double heading);
    double addNoise(double value);
    bool rayHitsObstacle(double angle, double distance);
    void updateSpatialGrid(double robotX, double robotY);
};
