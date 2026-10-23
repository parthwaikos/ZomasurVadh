#include "TileMap.h"
#include "AssetManager.h"
#include "Log.h"
#include <sstream>
#include <algorithm>

namespace Game {

bool TileMap::loadFromFile(const std::string& assetPath) {
    std::string content = Engine::AssetManager::getInstance().loadTextFile(assetPath);
    if (content.empty()) {
        LOGE("Failed to load map file: %s", assetPath.c_str());
        return false;
    }
    return loadFromString(content);
}

bool TileMap::loadFromString(const std::string& content) {
    mGrid.clear();
    mSpawnPoints.clear();
    mExitPoints.clear();
    mZombieSpawnPoints.clear();

    std::stringstream ss(content);
    std::string line;
    std::vector<std::string> lines;

    while (std::getline(ss, line)) {
        // Strip trailing \r or whitespace
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
            line.pop_back();
        }
        if (!line.empty()) {
            lines.push_back(line);
        }
    }

    if (lines.empty()) {
        LOGE("Empty map content");
        return false;
    }

    mHeight = static_cast<int>(lines.size());
    mWidth = static_cast<int>(lines[0].size());

    mGrid.resize(mHeight, std::vector<TileType>(mWidth, TileType::FLOOR));

    for (int y = 0; y < mHeight; ++y) {
        const std::string& row = lines[y];
        int rowLen = static_cast<int>(row.size());
        for (int x = 0; x < mWidth; ++x) {
            char ch = (x < rowLen) ? row[x] : '#';
            TileType type = TileType::FLOOR;

            switch (ch) {
                case '#': type = TileType::WALL; break;
                case '~': type = TileType::WATER; break;
                case 'S':
                    type = TileType::SPAWN_POINT;
                    mSpawnPoints.emplace_back(
                        static_cast<float>(x) * TILE_SIZE + TILE_SIZE * 0.5f,
                        static_cast<float>(y) * TILE_SIZE + TILE_SIZE * 0.5f
                    );
                    break;
                case 'E':
                    type = TileType::EXIT_POINT;
                    mExitPoints.emplace_back(
                        static_cast<float>(x) * TILE_SIZE + TILE_SIZE * 0.5f,
                        static_cast<float>(y) * TILE_SIZE + TILE_SIZE * 0.5f
                    );
                    break;
                case 'Z':
                    type = TileType::ZOMBIE_SPAWN;
                    mZombieSpawnPoints.emplace_back(
                        static_cast<float>(x) * TILE_SIZE + TILE_SIZE * 0.5f,
                        static_cast<float>(y) * TILE_SIZE + TILE_SIZE * 0.5f
                    );
                    break;
                case '.':
                default:
                    type = TileType::FLOOR;
                    break;
            }

            mGrid[y][x] = type;
        }
    }

    LOGI("TileMap loaded successfully: %dx%d (Spawns: %zu, Exits: %zu, ZombieSpawns: %zu)",
         mWidth, mHeight, mSpawnPoints.size(), mExitPoints.size(), mZombieSpawnPoints.size());
    return true;
}

bool TileMap::isWalkableTile(int tileX, int tileY) const {
    if (tileX < 0 || tileX >= mWidth || tileY < 0 || tileY >= mHeight) {
        return false;
    }
    TileType t = mGrid[tileY][tileX];
    return t != TileType::WALL && t != TileType::WATER;
}

bool TileMap::isWalkable(const Engine::Vec2& worldPos) const {
    int tileX = static_cast<int>(worldPos.x / TILE_SIZE);
    int tileY = static_cast<int>(worldPos.y / TILE_SIZE);
    return isWalkableTile(tileX, tileY);
}

TileType TileMap::getTileAt(int tileX, int tileY) const {
    if (tileX < 0 || tileX >= mWidth || tileY < 0 || tileY >= mHeight) {
        return TileType::WALL;
    }
    return mGrid[tileY][tileX];
}

TileType TileMap::getTileAtWorldPos(const Engine::Vec2& worldPos) const {
    int tileX = static_cast<int>(worldPos.x / TILE_SIZE);
    int tileY = static_cast<int>(worldPos.y / TILE_SIZE);
    return getTileAt(tileX, tileY);
}

Engine::Rect TileMap::getMapBounds() const {
    return Engine::Rect(0.0f, 0.0f, getWorldWidth(), getWorldHeight());
}

void TileMap::render(Engine::Renderer& renderer) {
    if (mWidth <= 0 || mHeight <= 0) return;

    float camX = 0.0f, camY = 0.0f, zoom = 1.0f;
    renderer.getCamera(camX, camY, zoom);

    float halfViewW = (renderer.getScreenWidth() * 0.5f) / zoom;
    float halfViewH = (renderer.getScreenHeight() * 0.5f) / zoom;

    int minTileX = std::max(0, static_cast<int>((camX - halfViewW - TILE_SIZE) / TILE_SIZE));
    int maxTileX = std::min(mWidth - 1, static_cast<int>((camX + halfViewW + TILE_SIZE) / TILE_SIZE));
    int minTileY = std::max(0, static_cast<int>((camY - halfViewH - TILE_SIZE) / TILE_SIZE));
    int maxTileY = std::min(mHeight - 1, static_cast<int>((camY + halfViewH + TILE_SIZE) / TILE_SIZE));

    for (int y = minTileY; y <= maxTileY; ++y) {
        for (int x = minTileX; x <= maxTileX; ++x) {
            float worldX = static_cast<float>(x) * TILE_SIZE;
            float worldY = static_cast<float>(y) * TILE_SIZE;
            TileType type = mGrid[y][x];

            switch (type) {
                case TileType::WALL:
                    // Brown wall
                    renderer.drawRect(worldX, worldY, TILE_SIZE, TILE_SIZE,
                                      0.40f, 0.25f, 0.12f, 1.0f);
                    // Subtle 3D edge highlight
                    renderer.drawRect(worldX, worldY, TILE_SIZE, 3.0f,
                                      0.55f, 0.35f, 0.18f, 1.0f);
                    renderer.drawRect(worldX, worldY, 3.0f, TILE_SIZE,
                                      0.55f, 0.35f, 0.18f, 1.0f);
                    break;

                case TileType::WATER:
                    // Dark blue water
                    renderer.drawRect(worldX, worldY, TILE_SIZE, TILE_SIZE,
                                      0.10f, 0.18f, 0.45f, 1.0f);
                    break;

                case TileType::EXIT_POINT:
                    // Green tint exit area
                    renderer.drawRect(worldX, worldY, TILE_SIZE, TILE_SIZE,
                                      0.20f, 0.70f, 0.30f, 0.85f);
                    renderer.drawRect(worldX + 8.0f, worldY + 8.0f, TILE_SIZE - 16.0f, TILE_SIZE - 16.0f,
                                      0.30f, 0.90f, 0.40f, 0.90f);
                    break;

                case TileType::SPAWN_POINT:
                case TileType::ZOMBIE_SPAWN:
                case TileType::FLOOR:
                default:
                    // Dark gray street / floor
                    renderer.drawRect(worldX, worldY, TILE_SIZE, TILE_SIZE,
                                      0.20f, 0.20f, 0.22f, 1.0f);
                    // Floor tile subtle inner border
                    renderer.drawRect(worldX + 1.0f, worldY + 1.0f, TILE_SIZE - 2.0f, TILE_SIZE - 2.0f,
                                      0.23f, 0.23f, 0.25f, 1.0f);
                    break;
            }
        }
    }
}

} // namespace Game
