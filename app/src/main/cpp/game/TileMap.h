#pragma once

#include "MathUtils.h"
#include "Renderer.h"
#include <vector>
#include <string>

namespace Game {

enum class TileType : char {
    FLOOR = '.',
    WALL = '#',
    WATER = '~',
    SPAWN_POINT = 'S',
    EXIT_POINT = 'E',
    ZOMBIE_SPAWN = 'Z'
};

class TileMap {
public:
    static constexpr float TILE_SIZE = 64.0f;

    TileMap() = default;
    ~TileMap() = default;

    bool loadFromString(const std::string& content);
    bool loadFromFile(const std::string& assetPath);
    void render(Engine::Renderer& renderer);

    bool isWalkable(const Engine::Vec2& worldPos) const;
    bool isWalkableTile(int tileX, int tileY) const;

    TileType getTileAt(int tileX, int tileY) const;
    TileType getTileAtWorldPos(const Engine::Vec2& worldPos) const;

    const std::vector<Engine::Vec2>& getSpawnPoints() const { return mSpawnPoints; }
    const std::vector<Engine::Vec2>& getExitPoints() const { return mExitPoints; }
    const std::vector<Engine::Vec2>& getZombieSpawnPoints() const { return mZombieSpawnPoints; }
    const std::vector<Engine::Vec2>& getWalkableTiles() const { return mWalkableTiles; }

    int getWidth() const { return mWidth; }
    int getHeight() const { return mHeight; }
    float getWorldWidth() const { return static_cast<float>(mWidth) * TILE_SIZE; }
    float getWorldHeight() const { return static_cast<float>(mHeight) * TILE_SIZE; }
    Engine::Rect getMapBounds() const;

private:
    int mWidth = 0;
    int mHeight = 0;
    std::vector<std::vector<TileType>> mGrid;

    std::vector<Engine::Vec2> mSpawnPoints;
    std::vector<Engine::Vec2> mExitPoints;
    std::vector<Engine::Vec2> mZombieSpawnPoints;
    std::vector<Engine::Vec2> mWalkableTiles;
};

} // namespace Game
