#pragma once

#include "Player.h"
#include "Zombie.h"
#include "Projectile.h"
#include "Pickup.h"
#include "TileMap.h"
#include "CollisionSystem.h"
#include "Renderer.h"
#include "MissionManager.h"
#include "TextureManager.h"
#include <vector>
#include <memory>

namespace Game {

struct Decal {
    Engine::Vec2 pos;
    Engine::SpriteId sprite;
    float rotation;
    float scale;
};

struct WorldProp {
    Engine::Vec2 pos;
    Engine::SpriteId sprite;
    float w;
    float h;
    float angle;
};

class GameWorld {
public:
    GameWorld();
    ~GameWorld() = default;

    bool init(int screenW, int screenH);
    void restart();
    void loadLevel(int levelIndex);

    void update(float dt);
    void render(Engine::Renderer& renderer);

    void handlePlayerInput(const Engine::Vec2& moveDir, bool sprint,
                           const Engine::Vec2& aimDir, bool fire,
                           bool reload, bool switchWeapon);

    void spawnZombie(ZombieType type, const Engine::Vec2& position);
    void spawnPickup(PickupType type, const Engine::Vec2& position, int amount = 1);

    const Player& getPlayer() const { return mPlayer; }
    Player& getPlayer() { return mPlayer; }

    int getCurrentWave() const { return mCurrentWave; }
    int getTargetWaves() const { return mTargetWaves; }
    int getZombiesKilled() const { return mZombiesKilled; }
    int getCoins() const { return mPlayer.getCoins(); }
    bool isObjectiveComplete() const { return mObjectiveComplete; }
    bool isGameOver() const { return mGameOver; }
    bool isMissionComplete() const { return mMissionComplete; }
    const MissionManager& getMissionManager() const { return mMissionManager; }
    MissionManager& getMissionManager() { return mMissionManager; }

private:
    void checkCollisions();
    void startNextWave();
    void spawnNextWaveZombie();
    void spawnMapSupplies(int minAmmoCrates, int minHealthPacks);
    void checkMissionObjectives();
    void onZombieDeath(const Engine::Vec2& position);

    Player mPlayer;
    std::vector<std::unique_ptr<Zombie>> mZombies;
    std::vector<Projectile> mProjectiles;
    std::vector<Pickup> mPickups;
    TileMap mTileMap;
    MissionManager mMissionManager;

    Engine::Vec2 mCameraPos{0.0f, 0.0f};
    float mCameraZoom = 1.0f;

    int mScreenWidth = 1920;
    int mScreenHeight = 1080;

    int mCurrentWave = 0;
    int mZombiesKilled = 0;
    int mZombiesRemainingInWave = 0;
    int mTotalZombiesInWave = 0;
    float mWaveSpawnTimer = 0.0f;
    float mBetweenWaveTimer = 0.0f;
    bool mWaveInProgress = false;

    int mTargetWaves = 5;
    bool mObjectiveComplete = false;
    bool mGameOver = false;
    bool mMissionComplete = false;

    std::vector<Decal> mDecals;
    std::vector<WorldProp> mProps;
    float mAtmosphereTimer = 0.0f;
    int mCurrentLevelIndex = 1;
};

} // namespace Game
