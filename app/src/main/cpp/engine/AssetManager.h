#pragma once

#include <android/asset_manager.h>
#include <string>
#include <vector>
#include <cstdint>

namespace Engine {

class AssetManager {
public:
    static AssetManager& getInstance() {
        static AssetManager instance;
        return instance;
    }

    void init(AAssetManager* assetManager);
    std::string loadTextFile(const std::string& path);
    std::vector<uint8_t> loadBinaryFile(const std::string& path);
    bool fileExists(const std::string& path);

    AAssetManager* getAAssetManager() const { return mAssetManager; }

private:
    AssetManager() = default;
    ~AssetManager() = default;
    AssetManager(const AssetManager&) = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    AAssetManager* mAssetManager = nullptr;
};

} // namespace Engine
