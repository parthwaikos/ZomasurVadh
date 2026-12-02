#include "TileMap.h"
#include "AssetManager.h"
#include "TextureManager.h"
#include "Log.h"
#include <sstream>
#include <algorithm>
#include <queue>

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
    mWalkableTiles.clear();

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

    // Run BFS flood-fill from player spawn(s) so only reachable zombie spawns and floor tiles are used
    std::vector<std::vector<bool>> reachable(mHeight, std::vector<bool>(mWidth, false));
    std::queue<std::pair<int, int>> bfsQueue;

    for (const auto& sp : mSpawnPoints) {
        int sx = static_cast<int>(sp.x / TILE_SIZE);
        int sy = static_cast<int>(sp.y / TILE_SIZE);
        if (isWalkableTile(sx, sy) && !reachable[sy][sx]) {
            reachable[sy][sx] = true;
            bfsQueue.push({sx, sy});
        }
    }

    // Fallback seed if no explicit 'S' was found
    if (bfsQueue.empty()) {
        for (int y = 0; y < mHeight && bfsQueue.empty(); ++y) {
            for (int x = 0; x < mWidth; ++x) {
                if (isWalkableTile(x, y)) {
                    reachable[y][x] = true;
                    bfsQueue.push({x, y});
                    break;
                }
            }
        }
    }

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};
    while (!bfsQueue.empty()) {
        auto [cx, cy] = bfsQueue.front();
        bfsQueue.pop();

        for (int dir = 0; dir < 4; ++dir) {
            int nx = cx + dx[dir];
            int ny = cy + dy[dir];
            if (isWalkableTile(nx, ny) && !reachable[ny][nx]) {
                reachable[ny][nx] = true;
                bfsQueue.push({nx, ny});
            }
        }
    }

    // Filter zombie spawns to only those reachable from player spawn
    std::vector<Engine::Vec2> validZombieSpawns;
    for (const auto& zp : mZombieSpawnPoints) {
        int zx = static_cast<int>(zp.x / TILE_SIZE);
        int zy = static_cast<int>(zp.y / TILE_SIZE);
        if (zx >= 0 && zx < mWidth && zy >= 0 && zy < mHeight && reachable[zy][zx]) {
            validZombieSpawns.push_back(zp);
        } else {
            LOGW("Filtered unreachable zombie spawn at tile (%d, %d)", zx, zy);
        }
    }
    mZombieSpawnPoints = std::move(validZombieSpawns);

    // Collect reachable walkable street/floor tiles for ammo & health supply spawns
    for (int y = 0; y < mHeight; ++y) {
        for (int x = 0; x < mWidth; ++x) {
            if (reachable[y][x] && mGrid[y][x] == TileType::FLOOR) {
                mWalkableTiles.emplace_back(
                    static_cast<float>(x) * TILE_SIZE + TILE_SIZE * 0.5f,
                    static_cast<float>(y) * TILE_SIZE + TILE_SIZE * 0.5f
                );
            }
        }
    }

    LOGI("TileMap loaded successfully: %dx%d (Spawns: %zu, Exits: %zu, ReachableZombieSpawns: %zu, WalkableFloors: %zu)",
         mWidth, mHeight, mSpawnPoints.size(), mExitPoints.size(), mZombieSpawnPoints.size(), mWalkableTiles.size());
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

            float cx = worldX + TILE_SIZE * 0.5f;
            float cy = worldY + TILE_SIZE * 0.5f;
            auto& tm = Engine::TextureManager::getInstance();

            switch (type) {
                case TileType::WALL: {
                    // Alternate between ruined brick, tin roof, and concrete
                    Engine::SpriteId wallSprite = ((x + y) % 3 == 0) 
                        ? Engine::SpriteId::TILE_WALL_TIN_ROOF 
                        : (((x * 3 + y) % 5 == 0) ? Engine::SpriteId::TILE_WALL_CONCRETE : Engine::SpriteId::TILE_WALL_RUINED_BRICK);

                    // Drop shadow underneath wall
                    renderer.drawRect(worldX + 4.0f, worldY + 4.0f, TILE_SIZE, TILE_SIZE, 0.0f, 0.0f, 0.0f, 0.35f);
                    tm.drawSprite(renderer, wallSprite, cx, cy, TILE_SIZE, TILE_SIZE);
                    break;
                }

                case TileType::WATER: {
                    tm.drawSprite(renderer, Engine::SpriteId::TILE_WATER_PUDDLE, cx, cy, TILE_SIZE, TILE_SIZE);
                    break;
                }

                case TileType::EXIT_POINT: {
                    tm.drawSprite(renderer, Engine::SpriteId::TILE_STREET_ASPHALT, cx, cy, TILE_SIZE, TILE_SIZE);
                    // Glowing extraction zone overlay
                    renderer.drawRect(worldX + 2.0f, worldY + 2.0f, TILE_SIZE - 4.0f, TILE_SIZE - 4.0f,
                                      0.2f, 0.85f, 0.35f, 0.45f);
                    renderer.drawRect(worldX + 8.0f, worldY + 8.0f, TILE_SIZE - 16.0f, TILE_SIZE - 16.0f,
                                      0.4f, 1.0f, 0.5f, 0.65f);
                    renderer.drawLight(cx, cy, TILE_SIZE * 1.2f, 0.2f, 0.9f, 0.4f, 0.35f);
                    break;
                }

                case TileType::SPAWN_POINT:
                case TileType::ZOMBIE_SPAWN:
                case TileType::FLOOR:
                default: {
                    // Varied weathered street terrain
                    int pattern = (x * 7 + y * 13) % 7;
                    Engine::SpriteId floorSprite = Engine::SpriteId::TILE_STREET_ASPHALT;
                    if (pattern == 1 || pattern == 3) {
                        floorSprite = Engine::SpriteId::TILE_STREET_CRACKED;
                    } else if (pattern == 2) {
                        floorSprite = Engine::SpriteId::TILE_PAVEMENT_STONE;
                    }
                    tm.drawSprite(renderer, floorSprite, cx, cy, TILE_SIZE, TILE_SIZE);
                    break;
                }
            }
        }
    }
}

} // namespace Game
