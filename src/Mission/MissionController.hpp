#pragma once

#include <string>
#include <vector>
#include <functional>
#include <memory>

enum class MissionState {
    IDLE,
    INITIALIZING,
    RUNNING,
    PAUSED,
    COMPLETED,
    FAILED,
    ABORTED
};

enum class MissionType {
    WAYPOINT_NAVIGATION,
    AREA_PATROL,
    OBJECT_SEARCH,
    FORMATION_FOLLOW,
    AUTONOMOUS_EXPLORATION,
    CUSTOM
};

struct MissionObjective {
    std::string description;
    bool completed;
    double progress;  // 0.0 to 1.0

    MissionObjective(const std::string& desc)
        : description(desc), completed(false), progress(0.0) {}
};

struct MissionParams {
    MissionType type;
    std::string name;
    std::vector<MissionObjective> objectives;
    double timeLimit;  // seconds, 0 for no limit
    int priorityLevel;

    MissionParams(MissionType t, const std::string& n)
        : type(t), name(n), timeLimit(0.0), priorityLevel(1) {}
};

class MissionController {
private:
    MissionState currentState;
    MissionParams currentMission;
    double missionStartTime;
    double missionElapsedTime;

    std::vector<MissionParams> missionQueue;
    std::vector<std::string> missionLog;

    // Callbacks
    using StateCallback = std::function<void(MissionState)>;
    using ObjectiveCallback = std::function<void(const MissionObjective&)>;

    StateCallback onStateChange;
    ObjectiveCallback onObjectiveComplete;

public:
    MissionController();

    void loadMission(const MissionParams& mission);
    void startMission();
    void pauseMission();
    void resumeMission();
    void abortMission();
    void completeMission();

    void update(double deltaTime);

    MissionState getState() const { return currentState; }
    std::string getStateName() const;
    double getMissionProgress() const;
    double getElapsedTime() const { return missionElapsedTime; }

    void addObjective(const std::string& description);
    void completeObjective(size_t index);
    void updateObjectiveProgress(size_t index, double progress);

    const MissionParams& getCurrentMission() const { return currentMission; }
    std::vector<std::string> getMissionLog() const { return missionLog; }

    void setStateCallback(StateCallback callback) { onStateChange = callback; }
    void setObjectiveCallback(ObjectiveCallback callback) { onObjectiveComplete = callback; }

    // Pre-defined mission templates
    static MissionParams createWaypointMission(const std::string& name);
    static MissionParams createPatrolMission(const std::string& name);
    static MissionParams createExplorationMission(const std::string& name);

private:
    void changeState(MissionState newState);
    void logEvent(const std::string& event);
};
