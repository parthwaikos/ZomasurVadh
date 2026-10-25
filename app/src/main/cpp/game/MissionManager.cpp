#include "MissionManager.h"
#include "Log.h"
#include <algorithm>

namespace Game {

std::string MissionObjective::getDescription() const {
    switch (type) {
        case Type::SURVIVE_WAVES:
            return "Survive " + std::to_string(targetCount) + " Waves (" +
                   std::to_string(currentCount) + "/" + std::to_string(targetCount) + ")";
        case Type::KILL_ZOMBIES:
            return "Kill " + std::to_string(targetCount) + " Zombies (" +
                   std::to_string(currentCount) + "/" + std::to_string(targetCount) + ")";
        case Type::REACH_EXIT:
            return completed ? "Extraction Zone Reached" : "Reach the Extraction Zone";
        case Type::COLLECT_ITEMS:
            return "Collect " + std::to_string(targetCount) + " Items (" +
                   std::to_string(currentCount) + "/" + std::to_string(targetCount) + ")";
        case Type::RESCUE_SURVIVORS:
            return "Rescue " + std::to_string(targetCount) + " Survivors (" +
                   std::to_string(currentCount) + "/" + std::to_string(targetCount) + ")";
        case Type::DEFEAT_BOSS:
            return completed ? "Boss Defeated" : "Defeat the Boss";
        default:
            return "Unknown Objective";
    }
}

MissionManager::MissionManager() {
    init();
}

void MissionManager::init() {
    setupLevels();
    mCurrentLevelIndex = 0;
    resetObjectives();
    LOGI("MissionManager initialized with %zu levels", mLevels.size());
}

void MissionManager::setupLevels() {
    mLevels.clear();

    // 1. Pune Outskirts
    {
        LevelConfig lvl;
        lvl.levelId = 1;
        lvl.name = "Pune";
        lvl.mapFile = "maps/pune_level1.txt";
        lvl.difficulty = 1;
        lvl.targetWaves = 5;
        lvl.rewardCoins = 100;
        lvl.hasBoss = false;
        lvl.bossWave = 0;

        MissionObjective o1;
        o1.type = MissionObjective::Type::SURVIVE_WAVES;
        o1.targetCount = 5;
        lvl.objectives.push_back(o1);

        MissionObjective o2;
        o2.type = MissionObjective::Type::REACH_EXIT;
        o2.targetCount = 1;
        lvl.objectives.push_back(o2);

        mLevels.push_back(lvl);
    }

    // 2. Mumbai Metro
    {
        LevelConfig lvl;
        lvl.levelId = 2;
        lvl.name = "Mumbai";
        lvl.mapFile = "maps/mumbai_level2.txt";
        lvl.difficulty = 2;
        lvl.targetWaves = 7;
        lvl.rewardCoins = 200;
        lvl.hasBoss = false;
        lvl.bossWave = 0;

        MissionObjective o1;
        o1.type = MissionObjective::Type::SURVIVE_WAVES;
        o1.targetCount = 7;
        lvl.objectives.push_back(o1);

        MissionObjective o2;
        o2.type = MissionObjective::Type::KILL_ZOMBIES;
        o2.targetCount = 30;
        lvl.objectives.push_back(o2);

        MissionObjective o3;
        o3.type = MissionObjective::Type::REACH_EXIT;
        o3.targetCount = 1;
        lvl.objectives.push_back(o3);

        mLevels.push_back(lvl);
    }

    // 3. Munnar Hills
    {
        LevelConfig lvl;
        lvl.levelId = 3;
        lvl.name = "Munnar";
        lvl.mapFile = "maps/munnar_level3.txt";
        lvl.difficulty = 3;
        lvl.targetWaves = 8;
        lvl.rewardCoins = 350;
        lvl.hasBoss = true;
        lvl.bossWave = 8;

        MissionObjective o1;
        o1.type = MissionObjective::Type::SURVIVE_WAVES;
        o1.targetCount = 8;
        lvl.objectives.push_back(o1);

        MissionObjective o2;
        o2.type = MissionObjective::Type::KILL_ZOMBIES;
        o2.targetCount = 50;
        lvl.objectives.push_back(o2);

        MissionObjective o3;
        o3.type = MissionObjective::Type::DEFEAT_BOSS;
        o3.targetCount = 1;
        lvl.objectives.push_back(o3);

        mLevels.push_back(lvl);
    }

    // 4. Manali Pass
    {
        LevelConfig lvl;
        lvl.levelId = 4;
        lvl.name = "Manali";
        lvl.mapFile = "maps/manali_level4.txt";
        lvl.difficulty = 4;
        lvl.targetWaves = 10;
        lvl.rewardCoins = 500;
        lvl.hasBoss = true;
        lvl.bossWave = 10;

        MissionObjective o1;
        o1.type = MissionObjective::Type::SURVIVE_WAVES;
        o1.targetCount = 10;
        lvl.objectives.push_back(o1);

        MissionObjective o2;
        o2.type = MissionObjective::Type::KILL_ZOMBIES;
        o2.targetCount = 80;
        lvl.objectives.push_back(o2);

        MissionObjective o3;
        o3.type = MissionObjective::Type::DEFEAT_BOSS;
        o3.targetCount = 1;
        lvl.objectives.push_back(o3);

        MissionObjective o4;
        o4.type = MissionObjective::Type::REACH_EXIT;
        o4.targetCount = 1;
        lvl.objectives.push_back(o4);

        mLevels.push_back(lvl);
    }
}

void MissionManager::setCurrentLevel(int index) {
    if (index >= 0 && index < static_cast<int>(mLevels.size())) {
        mCurrentLevelIndex = index;
        resetObjectives();
        LOGI("MissionManager: set current level to %d (%s)", index, mLevels[mCurrentLevelIndex].name.c_str());
    }
}

bool MissionManager::advanceToNextLevel() {
    if (mCurrentLevelIndex + 1 < static_cast<int>(mLevels.size())) {
        mCurrentLevelIndex++;
        resetObjectives();
        LOGI("MissionManager: advanced to level %d (%s)", mCurrentLevelIndex, mLevels[mCurrentLevelIndex].name.c_str());
        return true;
    }
    return false;
}

void MissionManager::updateObjective(MissionObjective::Type type, int count) {
    if (mCurrentLevelIndex < 0 || mCurrentLevelIndex >= static_cast<int>(mLevels.size())) {
        return;
    }

    auto& objectives = mLevels[mCurrentLevelIndex].objectives;
    for (auto& obj : objectives) {
        if (obj.type == type && !obj.completed) {
            obj.currentCount += count;
            if (obj.currentCount >= obj.targetCount) {
                obj.currentCount = obj.targetCount;
                obj.completed = true;
                LOGI("Objective completed: %s", obj.getDescription().c_str());
            }
        }
    }
}

void MissionManager::resetObjectives() {
    if (mCurrentLevelIndex >= 0 && mCurrentLevelIndex < static_cast<int>(mLevels.size())) {
        for (auto& obj : mLevels[mCurrentLevelIndex].objectives) {
            obj.currentCount = 0;
            obj.completed = false;
        }
    }
}

bool MissionManager::areAllObjectivesComplete() const {
    if (mCurrentLevelIndex < 0 || mCurrentLevelIndex >= static_cast<int>(mLevels.size())) {
        return false;
    }

    const auto& objectives = mLevels[mCurrentLevelIndex].objectives;
    if (objectives.empty()) {
        return true;
    }

    for (const auto& obj : objectives) {
        if (!obj.completed) {
            return false;
        }
    }
    return true;
}

float MissionManager::getObjectiveProgress() const {
    if (mCurrentLevelIndex < 0 || mCurrentLevelIndex >= static_cast<int>(mLevels.size())) {
        return 0.0f;
    }

    const auto& objectives = mLevels[mCurrentLevelIndex].objectives;
    if (objectives.empty()) {
        return 1.0f;
    }

    float totalProgress = 0.0f;
    for (const auto& obj : objectives) {
        if (obj.completed || obj.targetCount <= 0) {
            totalProgress += 1.0f;
        } else {
            totalProgress += static_cast<float>(obj.currentCount) / static_cast<float>(obj.targetCount);
        }
    }
    return totalProgress / static_cast<float>(objectives.size());
}

} // namespace Game
