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

    // Use Catmull-Rom spline for single-pass smooth interpolation
    // More efficient than iterative averaging
    std::vector<Point> smoothed;
    smoothed.reserve(rawPath.size() * iterations);

    for (size_t i = 0; i < rawPath.size() - 1; ++i) {
        Point p0 = (i == 0) ? rawPath[i] : rawPath[i - 1];
        Point p1 = rawPath[i];
        Point p2 = rawPath[i + 1];
        Point p3 = (i + 2 >= rawPath.size()) ? rawPath[i + 1] : rawPath[i + 2];

        // Interpolate between p1 and p2 using Catmull-Rom
        for (int t = 0; t < iterations; ++t) {
            double u = static_cast<double>(t) / iterations;
            double u2 = u * u;
            double u3 = u2 * u;

            // Catmull-Rom basis functions
            double b0 = -0.5 * u3 + u2 - 0.5 * u;
            double b1 = 1.5 * u3 - 2.5 * u2 + 1.0;
            double b2 = -1.5 * u3 + 2.0 * u2 + 0.5 * u;
            double b3 = 0.5 * u3 - 0.5 * u2;

            Point interpolated(
                b0 * p0.x + b1 * p1.x + b2 * p2.x + b3 * p3.x,
                b0 * p0.y + b1 * p1.y + b2 * p2.y + b3 * p3.y
            );
            smoothed.push_back(interpolated);
        }
    }

    // Add final point
    smoothed.push_back(rawPath.back());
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
