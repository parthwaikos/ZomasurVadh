#pragma once

#include <string>
#include <cstdint>

namespace Game {

struct SaveData {
    uint32_t magic = 0x5A4F4D41;
    uint32_t version = 2;
    int coins = 0;
    int currentLevel = 1;
    int unlockedLevels = 1;
    int selectedCharacter = 0;
    int highScore = 0;
    int totalKills = 0;
    int totalDeaths = 0;
    int totalMissionsCompleted = 0;
    bool weaponUnlocked[6] = {false, true, false, false, false, false};
    int inventoryItemCounts[6] = {0, 0, 0, 0, 0, 0};
    float masterVolume = 1.0f;
    float sfxVolume = 1.0f;
    float controlSensitivity = 1.0f;
};

class SaveManager {
public:
    static bool save(const SaveData& data, const std::string& path);
    static SaveData load(const std::string& path);
    static bool hasSaveFile(const std::string& path);
    static std::string getDefaultSavePath(const std::string& internalDataPath);
};

} // namespace Game
