#include "MissionController.hpp"
#include <sstream>
#include <iomanip>

MissionController::MissionController()
    : currentState(MissionState::IDLE), missionStartTime(0.0), missionElapsedTime(0.0),
      currentMission(MissionType::CUSTOM, "No Mission") {}

void MissionController::loadMission(const MissionParams& mission) {
    currentMission = mission;
    changeState(MissionState::INITIALIZING);
    logEvent("Mission loaded: " + mission.name);
}

void MissionController::startMission() {
    if (currentState == MissionState::INITIALIZING || currentState == MissionState::PAUSED) {
        changeState(MissionState::RUNNING);
        missionStartTime = missionElapsedTime;
        logEvent("Mission started");
    }
}

void MissionController::pauseMission() {
    if (currentState == MissionState::RUNNING) {
        changeState(MissionState::PAUSED);
        logEvent("Mission paused");
    }
}

void MissionController::resumeMission() {
    if (currentState == MissionState::PAUSED) {
        changeState(MissionState::RUNNING);
        logEvent("Mission resumed");
    }
}

void MissionController::abortMission() {
    changeState(MissionState::ABORTED);
    logEvent("Mission aborted");
}

void MissionController::completeMission() {
    changeState(MissionState::COMPLETED);
    logEvent("Mission completed successfully");
}

void MissionController::update(double deltaTime) {
    if (currentState == MissionState::RUNNING) {
        missionElapsedTime += deltaTime;

        // Check time limit
        if (currentMission.timeLimit > 0.0 && missionElapsedTime >= currentMission.timeLimit) {
            logEvent("Mission time limit exceeded");
            abortMission();
        }

        // Check if all objectives completed
        bool allCompleted = true;
        for (const auto& obj : currentMission.objectives) {
            if (!obj.completed) {
                allCompleted = false;
                break;
            }
        }

        if (allCompleted && !currentMission.objectives.empty()) {
            completeMission();
        }
    }
}

std::string MissionController::getStateName() const {
    switch (currentState) {
        case MissionState::IDLE:         return "IDLE";
        case MissionState::INITIALIZING: return "INITIALIZING";
        case MissionState::RUNNING:      return "RUNNING";
        case MissionState::PAUSED:       return "PAUSED";
        case MissionState::COMPLETED:    return "COMPLETED";
        case MissionState::FAILED:       return "FAILED";
        case MissionState::ABORTED:      return "ABORTED";
        default:                         return "UNKNOWN";
    }
}

double MissionController::getMissionProgress() const {
    if (currentMission.objectives.empty()) return 0.0;

    double totalProgress = 0.0;
    for (const auto& obj : currentMission.objectives) {
        totalProgress += obj.progress;
    }

    return totalProgress / currentMission.objectives.size();
}

void MissionController::addObjective(const std::string& description) {
    currentMission.objectives.emplace_back(description);
    logEvent("Objective added: " + description);
}

void MissionController::completeObjective(size_t index) {
    if (index < currentMission.objectives.size()) {
        currentMission.objectives[index].completed = true;
        currentMission.objectives[index].progress = 1.0;

        if (onObjectiveComplete) {
            onObjectiveComplete(currentMission.objectives[index]);
        }

        logEvent("Objective completed: " + currentMission.objectives[index].description);
    }
}

void MissionController::updateObjectiveProgress(size_t index, double progress) {
    if (index < currentMission.objectives.size()) {
        currentMission.objectives[index].progress = progress;
    }
}

void MissionController::changeState(MissionState newState) {
    currentState = newState;
    if (onStateChange) {
        onStateChange(newState);
    }
}

void MissionController::logEvent(const std::string& event) {
    std::stringstream ss;
    ss << "[" << std::fixed << std::setprecision(2) << missionElapsedTime << "s] " << event;
    missionLog.push_back(ss.str());
}

MissionParams MissionController::createWaypointMission(const std::string& name) {
    MissionParams mission(MissionType::WAYPOINT_NAVIGATION, name);
    mission.objectives.emplace_back("Navigate to all waypoints");
    mission.objectives.emplace_back("Maintain safe speed");
    mission.objectives.emplace_back("Avoid obstacles");
    return mission;
}

MissionParams MissionController::createPatrolMission(const std::string& name) {
    MissionParams mission(MissionType::AREA_PATROL, name);
    mission.objectives.emplace_back("Patrol designated area");
    mission.objectives.emplace_back("Report anomalies");
    mission.objectives.emplace_back("Complete patrol circuit");
    return mission;
}

MissionParams MissionController::createExplorationMission(const std::string& name) {
    MissionParams mission(MissionType::AUTONOMOUS_EXPLORATION, name);
    mission.objectives.emplace_back("Map unknown terrain");
    mission.objectives.emplace_back("Identify points of interest");
    mission.objectives.emplace_back("Return to start position");
    return mission;
}
