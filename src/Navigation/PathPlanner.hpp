#pragma once

#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>

// Cache-aligned for better CPU performance
struct alignas(16) Point {
    double x;
    double y;

    Point(double x_ = 0.0, double y_ = 0.0) : x(x_), y(y_) {}

    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }

    double angleTo(const Point& other) const {
        return std::atan2(other.y - y, other.x - x);
    }
};

// Cache-aligned waypoint structure
struct alignas(32) Waypoint {
    Point position;
    double speed;
    double tolerance;

    Waypoint(Point pos, double spd = 1.5, double tol = 0.5)
        : position(pos), speed(spd), tolerance(tol) {}
};

class PathPlanner {
private:
    std::vector<Waypoint> waypoints;
    size_t currentWaypointIndex;
    Point currentPosition;
    bool pathActive;

    // A* pathfinding support
    struct Node {
        Point position;
        double gCost;  // Cost from start
        double hCost;  // Heuristic to goal
        double fCost() const { return gCost + hCost; }
        Node* parent;

        Node(Point pos, double g, double h, Node* p = nullptr)
            : position(pos), gCost(g), hCost(h), parent(p) {}
    };

public:
    PathPlanner();

    void addWaypoint(const Waypoint& waypoint);
    void addWaypoint(double x, double y, double speed = 1.5);
    void clearWaypoints();

    bool hasActiveWaypoint() const;
    Waypoint getCurrentWaypoint() const;
    bool advanceToNextWaypoint();

    void updatePosition(double x, double y);
    bool isWaypointReached() const;

    double getDistanceToWaypoint() const;
    double getAngleToWaypoint() const;

    std::vector<Waypoint> getPath() const { return waypoints; }
    size_t getWaypointCount() const noexcept { return waypoints.size(); }
    size_t getCurrentWaypointIndex() const noexcept { return currentWaypointIndex; }

    // Path statistics
    double getTotalPathLength() const noexcept {
        double total = 0.0;
        for (size_t i = 1; i < waypoints.size(); ++i) {
            total += waypoints[i-1].position.distanceTo(waypoints[i].position);
        }
        return total;
    }

    double getRemainingPathLength() const noexcept {
        if (!hasActiveWaypoint()) return 0.0;
        double remaining = currentPosition.distanceTo(waypoints[currentWaypointIndex].position);
        for (size_t i = currentWaypointIndex + 1; i < waypoints.size(); ++i) {
            remaining += waypoints[i-1].position.distanceTo(waypoints[i].position);
        }
        return remaining;
    }

    // Path optimization
    void optimizePath();
    std::vector<Point> smoothPath(const std::vector<Point>& rawPath, int iterations = 10);

    // Pure pursuit algorithm
    Point getPurePursuitTarget(double lookAheadDistance) const;
};
