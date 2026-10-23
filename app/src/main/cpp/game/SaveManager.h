#pragma once

#include <string>
#include <cstdint>

namespace Game {

struct SaveData {
    uint32_t magic = 0x5A4F4D41; // 'ZOMA'
    uint32_t version = 1;
    int coins = 0;
    int currentLevel = 1;
    int unlockedLevels = 1;
    int selectedCharacter = 0;
    int highScore = 0;
    int totalKills = 0;
};

class SaveManager {
public:
    static bool save(const SaveData& data, const std::string& path);
    static SaveData load(const std::string& path);
    static bool hasSaveFile(const std::string& path);
    static std::string getDefaultSavePath(const std::string& internalDataPath);
};

} // namespace Game
