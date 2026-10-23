#include "AssetManager.h"
#include "Log.h"

namespace Engine {

void AssetManager::init(AAssetManager* assetManager) {
    mAssetManager = assetManager;
    LOGI("AssetManager initialized with AAssetManager %p", mAssetManager);
}

std::string AssetManager::loadTextFile(const std::string& path) {
    if (!mAssetManager) {
        LOGE("AssetManager not initialized when loading %s", path.c_str());
        return "";
    }

    AAsset* asset = AAssetManager_open(mAssetManager, path.c_str(), AASSET_MODE_BUFFER);
    if (!asset) {
        LOGE("Failed to open asset text file: %s", path.c_str());
        return "";
    }

    off_t length = AAsset_getLength(asset);
    std::string content;
    content.resize(static_cast<size_t>(length));

    int bytesRead = AAsset_read(asset, &content[0], length);
    AAsset_close(asset);

    if (bytesRead < 0) {
        LOGE("Failed to read asset text file: %s", path.c_str());
        return "";
    }

    LOGI("Loaded asset text file: %s (%zu bytes)", path.c_str(), content.size());
    return content;
}

std::vector<uint8_t> AssetManager::loadBinaryFile(const std::string& path) {
    std::vector<uint8_t> buffer;
    if (!mAssetManager) {
        LOGE("AssetManager not initialized when loading %s", path.c_str());
        return buffer;
    }

    AAsset* asset = AAssetManager_open(mAssetManager, path.c_str(), AASSET_MODE_BUFFER);
    if (!asset) {
        LOGE("Failed to open asset binary file: %s", path.c_str());
        return buffer;
    }

    off_t length = AAsset_getLength(asset);
    buffer.resize(static_cast<size_t>(length));

    int bytesRead = AAsset_read(asset, buffer.data(), length);
    AAsset_close(asset);

    if (bytesRead < 0) {
        LOGE("Failed to read asset binary file: %s", path.c_str());
        buffer.clear();
        return buffer;
    }

    LOGI("Loaded asset binary file: %s (%zu bytes)", path.c_str(), buffer.size());
    return buffer;
}

bool AssetManager::fileExists(const std::string& path) {
    if (!mAssetManager) {
        return false;
    }

    AAsset* asset = AAssetManager_open(mAssetManager, path.c_str(), AASSET_MODE_UNKNOWN);
    if (asset) {
        AAsset_close(asset);
        return true;
    }
    return false;
}

} // namespace Engine
