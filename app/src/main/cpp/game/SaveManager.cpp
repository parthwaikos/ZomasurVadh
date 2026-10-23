#include "SaveManager.h"
#include "Log.h"
#include <fstream>

namespace Game {

std::string SaveManager::getDefaultSavePath(const std::string& internalDataPath) {
    if (internalDataPath.empty()) {
        return "savedata.bin";
    }
    if (internalDataPath.back() == '/' || internalDataPath.back() == '\\') {
        return internalDataPath + "savedata.bin";
    }
    return internalDataPath + "/savedata.bin";
}

bool SaveManager::hasSaveFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    return file.good();
}

bool SaveManager::save(const SaveData& data, const std::string& path) {
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        LOGE("Failed to open save file for writing: %s", path.c_str());
        return false;
    }

    file.write(reinterpret_cast<const char*>(&data), sizeof(SaveData));
    if (!file.good()) {
        LOGE("Error writing save file: %s", path.c_str());
        return false;
    }

    LOGI("Successfully saved game data to: %s", path.c_str());
    return true;
}

SaveData SaveManager::load(const std::string& path) {
    SaveData data;
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        LOGW("Save file not found, returning defaults: %s", path.c_str());
        return data;
    }

    file.read(reinterpret_cast<char*>(&data), sizeof(SaveData));
    if (!file.good()) {
        LOGE("Failed to read save file completely: %s", path.c_str());
        return SaveData();
    }

    if (data.magic != 0x5A4F4D41) {
        LOGE("Save file corrupted (bad magic number): %s", path.c_str());
        return SaveData();
    }

    LOGI("Successfully loaded save data from: %s (coins=%d, level=%d)", path.c_str(), data.coins, data.currentLevel);
    return data;
}

} // namespace Game
