#include "PathPlanner.hpp"

PathPlanner::PathPlanner() : currentWaypointIndex(0), pathActive(false) {}

void PathPlanner::addWaypoint(const Waypoint& waypoint) {
    waypoints.push_back(waypoint);
    if (!pathActive) {
        pathActive = true;
        currentWaypointIndex = 0;
    }
}

void PathPlanner::addWaypoint(double x, double y, double speed) {
    addWaypoint(Waypoint(Point(x, y), speed));
}

void PathPlanner::clearWaypoints() {
    waypoints.clear();
    currentWaypointIndex = 0;
    pathActive = false;
}

bool PathPlanner::hasActiveWaypoint() const {
    return pathActive && currentWaypointIndex < waypoints.size();
}

Waypoint PathPlanner::getCurrentWaypoint() const {
    if (hasActiveWaypoint()) {
        return waypoints[currentWaypointIndex];
    }
    return Waypoint(currentPosition, 0.0);
}

bool PathPlanner::advanceToNextWaypoint() {
    if (currentWaypointIndex < waypoints.size() - 1) {
        currentWaypointIndex++;
        return true;
    } else {
        pathActive = false;
        return false;
    }
}

void PathPlanner::updatePosition(double x, double y) {
    currentPosition = Point(x, y);

    if (hasActiveWaypoint() && isWaypointReached()) {
        advanceToNextWaypoint();
    }
}

bool PathPlanner::isWaypointReached() const {
    if (!hasActiveWaypoint()) return false;

    Waypoint current = getCurrentWaypoint();
    double distance = currentPosition.distanceTo(current.position);
    return distance <= current.tolerance;
}

double PathPlanner::getDistanceToWaypoint() const {
    if (!hasActiveWaypoint()) return 0.0;

    Waypoint current = getCurrentWaypoint();
    return currentPosition.distanceTo(current.position);
}

double PathPlanner::getAngleToWaypoint() const {
    if (!hasActiveWaypoint()) return 0.0;

    Waypoint current = getCurrentWaypoint();
    return currentPosition.angleTo(current.position);
}

void PathPlanner::optimizePath() {
    if (waypoints.size() < 3) return;

    std::vector<Waypoint> optimized;
    optimized.push_back(waypoints.front());

    for (size_t i = 1; i < waypoints.size() - 1; ++i) {
        Point prev = waypoints[i - 1].position;
        Point curr = waypoints[i].position;
        Point next = waypoints[i + 1].position;

        // Calculate angles
        double angle1 = prev.angleTo(curr);
        double angle2 = curr.angleTo(next);
        double angleDiff = std::abs(angle2 - angle1);

        // Keep waypoint if there's a significant direction change
        if (angleDiff > 0.1) {  // ~5.7 degrees
            optimized.push_back(waypoints[i]);
        }
    }

    optimized.push_back(waypoints.back());
    waypoints = optimized;
}

std::vector<Point> PathPlanner::smoothPath(const std::vector<Point>& rawPath, int iterations) {
    if (rawPath.size() < 3) return rawPath;

    std::vector<Point> smoothed = rawPath;

    for (int iter = 0; iter < iterations; ++iter) {
        for (size_t i = 1; i < smoothed.size() - 1; ++i) {
            Point prev = smoothed[i - 1];
            Point next = smoothed[i + 1];

            // Average neighboring points
            smoothed[i].x = (prev.x + smoothed[i].x + next.x) / 3.0;
            smoothed[i].y = (prev.y + smoothed[i].y + next.y) / 3.0;
        }
    }

    return smoothed;
}

Point PathPlanner::getPurePursuitTarget(double lookAheadDistance) const {
    if (!hasActiveWaypoint()) return currentPosition;

    Waypoint target = getCurrentWaypoint();
    double distance = getDistanceToWaypoint();

    // If we're far from the waypoint, return a point along the path
    if (distance > lookAheadDistance) {
        double angle = getAngleToWaypoint();
        return Point(
            currentPosition.x + lookAheadDistance * std::cos(angle),
            currentPosition.y + lookAheadDistance * std::sin(angle)
        );
    }

    return target.position;
}
