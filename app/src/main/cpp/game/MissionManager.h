#pragma once
#include "MathUtils.h"
#include <string>
#include <vector>

namespace Game {

struct MissionObjective {
    enum class Type {
        SURVIVE_WAVES,
        KILL_ZOMBIES,
        REACH_EXIT,
        COLLECT_ITEMS,
        RESCUE_SURVIVORS,
        DEFEAT_BOSS
    };
    Type type;
    int targetCount = 1;
    int currentCount = 0;
    bool completed = false;
    std::string getDescription() const;
};

struct LevelConfig {
    int levelId = 1;
    std::string name;
    std::string mapFile;
    int difficulty = 1;
    int targetWaves = 5;
    std::vector<MissionObjective> objectives;
    int rewardCoins = 100;
    bool hasBoss = false;
    int bossWave = 0;
};

class MissionManager {
public:
    MissionManager();
    ~MissionManager() = default;
    void init();
    const LevelConfig& getCurrentLevel() const { return mLevels[mCurrentLevelIndex]; }
    int getCurrentLevelIndex() const { return mCurrentLevelIndex; }
    int getLevelCount() const { return static_cast<int>(mLevels.size()); }
    const LevelConfig& getLevel(int index) const { return mLevels[index]; }
    void setCurrentLevel(int index);
    bool advanceToNextLevel();
    void updateObjective(MissionObjective::Type type, int count = 1);
    void resetObjectives();
    bool areAllObjectivesComplete() const;
    float getObjectiveProgress() const;
    const std::vector<LevelConfig>& getAllLevels() const { return mLevels; }
private:
    void setupLevels();
    std::vector<LevelConfig> mLevels;
    int mCurrentLevelIndex = 0;
};
} // namespace Game
