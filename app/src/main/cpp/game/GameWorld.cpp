#include "GameWorld.h"
#include "MissionManager.h"
#include "AssetManager.h"
#include "AudioManager.h"
#include "Log.h"
#include <algorithm>

namespace Game {

GameWorld::GameWorld() {
}

bool GameWorld::init(int screenW, int screenH) {
    mScreenWidth = screenW;
    mScreenHeight = screenH;

    // Load Pune level 1 map
    bool loaded = mTileMap.loadFromFile("maps/pune_level1.txt");
    if (!loaded) {
        LOGW("Could not load maps/pune_level1.txt via AssetManager, generating fallback urban map");
        // Simple fallback map string
        std::string fallback =
            "########################################\n"
            "#............Z.............Z..........E#\n"
            "#.####.#######.#####.#######.#########.#\n"
            "#.####.#.....#.#####.#.....#.#########.#\n"
            "#.####.#..Z..#.#####.#..Z..#.#########.#\n"
            "#.####.#.....#.......#.....#...........#\n"
            "#......#######.#####.#######.#########.#\n"
            "#.####.........#...#.........#.......#.#\n"
            "#.####.#######.#.~.#.#######.#.#####.#.#\n"
            "#......#.....#.#~~~#.#.....#.#.#...#.#.#\n"
            "#.####.#..Z..#.~~~~#.#..Z..#.#.#.Z.#.#.#\n"
            "#.####.#.....#.#####.#.....#.#.#####.#.#\n"
            "#......#######.......#######.#.......#.#\n"
            "#.####.........#####.........#########.#\n"
            "#.####.#######.#...#.#######...........#\n"
            "#......#.....#.#.Z.#.#.....#.#########.#\n"
            "#.####.#..Z..#.#####.#..Z..#.#.......#.#\n"
            "#.####.#.....#.......#.....#.#.#####.#.#\n"
            "#......#######.#####.#######.#.#...#.#.#\n"
            "#.####.........#...#.........#.#.Z.#.#.#\n"
            "#.####.#######.#.~.#.#######.#.#####.#.#\n"
            "#......#.....#.~~~~#.#.....#.#.......#.#\n"
            "#.####.#..Z..#.~~~.#.#..Z..#.#########.#\n"
            "#.####.#.....#.#...#.#.....#...........#\n"
            "#......#######.#####.#######.#########.#\n"
            "#.####.......................#.......#.#\n"
            "#.####.#######.#####.#######.#.#####.#.#\n"
            "#S.....#.....#.#...#.#.....#...#...#.#.#\n"
            "#......#..Z..#.#.Z.#.#..Z..#####.Z.#.#.#\n"
            "########################################\n";
        mTileMap.loadFromString(fallback);
    }

    mMissionManager.init();
    mTargetWaves = mMissionManager.getCurrentLevel().targetWaves;

    restart();
    return true;
}

void GameWorld::loadLevel(int levelIndex) {
    mMissionManager.setCurrentLevel(levelIndex);
    mMissionManager.resetObjectives();
    const auto& level = mMissionManager.getCurrentLevel();
    mTargetWaves = level.targetWaves;

    bool loaded = mTileMap.loadFromFile(level.mapFile);
    if (!loaded) {
        LOGW("Failed to load map: %s", level.mapFile.c_str());
        std::string fallback =
            "########################################\n"
            "#............Z.............Z..........E#\n"
            "#.####.#######.#####.#######.#########.#\n"
            "#.####.#.....#.#####.#.....#.#########.#\n"
            "#.####.#..Z..#.#####.#..Z..#.#########.#\n"
            "#.####.#.....#.......#.....#...........#\n"
            "#......#######.#####.#######.#########.#\n"
            "#.####.........#...#.........#.......#.#\n"
            "#.####.#######.#.~.#.#######.#.#####.#.#\n"
            "#......#.....#.#~~~#.#.....#.#.#...#.#.#\n"
            "#.####.#..Z..#.~~~~#.#..Z..#.#.#.Z.#.#.#\n"
            "#.####.#.....#.#####.#.....#.#.#####.#.#\n"
            "#......#######.......#######.#.......#.#\n"
            "#.####.........#####.........#########.#\n"
            "#.####.#######.#...#.#######...........#\n"
            "#......#.....#.#.Z.#.#.....#.#########.#\n"
            "#.####.#..Z..#.#####.#..Z..#.#.......#.#\n"
            "#.####.#.....#.......#.....#.#.#####.#.#\n"
            "#......#######.#####.#######.#.#...#.#.#\n"
            "#.####.........#...#.........#.#.Z.#.#.#\n"
            "#.####.#######.#.~.#.#######.#.#####.#.#\n"
            "#......#.....#.~~~~#.#.....#.#.......#.#\n"
            "#.####.#..Z..#.~~~.#.#..Z..#.#########.#\n"
            "#.####.#.....#.#...#.#.....#...........#\n"
            "#......#######.#####.#######.#########.#\n"
            "#.####.......................#.......#.#\n"
            "#.####.#######.#####.#######.#.#####.#.#\n"
            "#S.....#.....#.#...#.#.....#...#...#.#.#\n"
            "#......#..Z..#.#.Z.#.#..Z..#####.Z.#.#.#\n"
            "########################################\n";
        mTileMap.loadFromString(fallback);
    }
    restart();
}

void GameWorld::restart() {
    mZombies.clear();
    mProjectiles.clear();
    mPickups.clear();

    mCurrentWave = 0;
    mZombiesKilled = 0;
    mZombiesRemainingInWave = 0;
    mTotalZombiesInWave = 0;
    mWaveSpawnTimer = 0.0f;
    mBetweenWaveTimer = 0.0f;
    mWaveInProgress = false;
    mObjectiveComplete = false;
    mGameOver = false;
    mMissionComplete = false;

    // Reset player position at spawn point
    Engine::Vec2 startPos(128.0f, mTileMap.getWorldHeight() - 150.0f);
    if (!mTileMap.getSpawnPoints().empty()) {
        startPos = mTileMap.getSpawnPoints()[0];
    }

    mPlayer = Player(startPos);
    mCameraPos = mPlayer.getCenter();

    // Start wave 1 immediately
    startNextWave();
}

void GameWorld::startNextWave() {
    mCurrentWave++;
    mWaveInProgress = true;
    mBetweenWaveTimer = 0.0f;
    mWaveSpawnTimer = 0.0f;

    // Wave progression
    // Wave 1 = 5
    // Each wave adds 2-3
    mTotalZombiesInWave = 5 + (mCurrentWave - 1) * 3;
    mZombiesRemainingInWave = mTotalZombiesInWave;

    const auto& level = mMissionManager.getCurrentLevel();
    if (level.hasBoss && mCurrentWave == level.bossWave) {
        // Last zombie of boss wave is a boss
        // Already handled by type selection in spawnNextWaveZombie
    }
    mMissionManager.updateObjective(MissionObjective::Type::SURVIVE_WAVES, 1);

    LOGI("Starting Wave %d (%d zombies incoming)", mCurrentWave, mTotalZombiesInWave);
}

void GameWorld::spawnNextWaveZombie() {
    if (mZombiesRemainingInWave <= 0) return;

    // Choose zombie type based on current wave
    ZombieType type = ZombieType::NORMAL;

    const auto& level = mMissionManager.getCurrentLevel();
    if (level.hasBoss && mCurrentWave == level.bossWave && mZombiesRemainingInWave == 1) {
        type = ZombieType::BOSS;
    } else if (mCurrentWave >= 8 && mZombiesRemainingInWave == 1) {
        type = ZombieType::BOSS;
    } else if (mCurrentWave >= 7 && Engine::randomFloat(0.0f, 1.0f) < 0.20f) {
        type = ZombieType::ELITE;
    } else if (mCurrentWave >= 5 && Engine::randomFloat(0.0f, 1.0f) < 0.25f) {
        type = ZombieType::TANK;
    } else if (mCurrentWave >= 3 && Engine::randomFloat(0.0f, 1.0f) < 0.35f) {
        type = ZombieType::FAST;
    }

    // Pick spawn location
    Engine::Vec2 spawnPos;
    const auto& zombieSpawns = mTileMap.getZombieSpawnPoints();
    if (!zombieSpawns.empty()) {
        int idx = Engine::randomInt(0, static_cast<int>(zombieSpawns.size() - 1));
        spawnPos = zombieSpawns[idx];
    } else {
        // Fallback: spawn at random distance from player
        float angle = Engine::randomFloat(0.0f, Engine::TWO_PI);
        float dist = Engine::randomFloat(350.0f, 700.0f);
        spawnPos = mPlayer.getCenter() + Engine::Vec2::fromAngle(angle) * dist;
    }

    spawnZombie(type, spawnPos);
    mZombiesRemainingInWave--;
}

void GameWorld::spawnZombie(ZombieType type, const Engine::Vec2& position) {
    auto zombie = Zombie::createZombie(type, position);
    if (zombie) {
        mZombies.push_back(std::move(zombie));
    }
}

void GameWorld::spawnPickup(PickupType type, const Engine::Vec2& position, int amount) {
    mPickups.emplace_back(type, position, amount);
}

void GameWorld::handlePlayerInput(const Engine::Vec2& moveDir, bool sprint,
                                  const Engine::Vec2& aimDir, bool fire,
                                  bool reload, bool switchWeapon) {
    if (mGameOver || mMissionComplete) return;

    mPlayer.move(moveDir, sprint, 1.0f / 60.0f);

    if (aimDir.lengthSquared() > 0.01f) {
        mPlayer.setAimDirection(aimDir);
    }

    if (fire) {
        std::vector<ProjectileData> projs = mPlayer.shoot();
        if (!projs.empty()) {
            Engine::AudioManager::getInstance().playSound(Engine::SoundId::SHOOT);
            for (const auto& p : projs) {
                mProjectiles.emplace_back(p.origin, p.direction, p.speed, p.damage, p.range);
            }
        }
    }

    if (reload) {
        mPlayer.reload();
        Engine::AudioManager::getInstance().playSound(Engine::SoundId::RELOAD);
    }

    if (switchWeapon) {
        mPlayer.switchNextWeapon();
    }
}

void GameWorld::update(float dt) {
    if (mGameOver || mMissionComplete) return;

    // Check player status
    if (!mPlayer.isAlive()) {
        mGameOver = true;
        LOGI("Game Over! Player died at Wave %d with %d kills", mCurrentWave, mZombiesKilled);
        return;
    }

    // Update Player
    mPlayer.update(dt);
    CollisionSystem::resolveEntityTileMap(mPlayer, mTileMap);

    // Smooth camera following player
    Engine::Vec2 playerCenter = mPlayer.getCenter();
    float camFollowSpeed = 6.0f;
    mCameraPos.x = Engine::lerp(mCameraPos.x, playerCenter.x, dt * camFollowSpeed);
    mCameraPos.y = Engine::lerp(mCameraPos.y, playerCenter.y, dt * camFollowSpeed);

    // Clamp camera to map edges
    float halfViewW = (mScreenWidth * 0.5f) / mCameraZoom;
    float halfViewH = (mScreenHeight * 0.5f) / mCameraZoom;
    float mapW = mTileMap.getWorldWidth();
    float mapH = mTileMap.getWorldHeight();

    if (mapW > halfViewW * 2.0f) {
        mCameraPos.x = Engine::clamp(mCameraPos.x, halfViewW, mapW - halfViewW);
    } else {
        mCameraPos.x = mapW * 0.5f;
    }

    if (mapH > halfViewH * 2.0f) {
        mCameraPos.y = Engine::clamp(mCameraPos.y, halfViewH, mapH - halfViewH);
    } else {
        mCameraPos.y = mapH * 0.5f;
    }

    // Update Projectiles
    for (auto& proj : mProjectiles) {
        proj.update(dt);
    }
    mProjectiles.erase(
        std::remove_if(mProjectiles.begin(), mProjectiles.end(),
                       [](const Projectile& p) { return !p.isActive(); }),
        mProjectiles.end()
    );

    // Update Pickups
    for (auto& pickup : mPickups) {
        pickup.update(dt);
    }
    mPickups.erase(
        std::remove_if(mPickups.begin(), mPickups.end(),
                       [](const Pickup& p) { return !p.isActive(); }),
        mPickups.end()
    );

    // Update Zombies
    for (auto& zombie : mZombies) {
        if (zombie && zombie->isActive()) {
            zombie->updateAI(playerCenter, dt);
            zombie->update(dt);
            CollisionSystem::resolveEntityTileMap(*zombie, mTileMap);
        }
    }

    // Zombie vs Zombie separation
    for (size_t i = 0; i < mZombies.size(); ++i) {
        for (size_t j = i + 1; j < mZombies.size(); ++j) {
            if (mZombies[i]->isActive() && mZombies[j]->isActive()) {
                CollisionSystem::resolveEntityEntity(*mZombies[i], *mZombies[j]);
            }
        }
    }

    // Process collisions
    checkCollisions();

    // Check dead zombies and drop pickups
    for (auto& zombie : mZombies) {
        if (zombie && !zombie->isAlive() && zombie->isActive()) {
            zombie->setActive(false);
            if (zombie->getType() == ZombieType::BOSS) {
                mMissionManager.updateObjective(MissionObjective::Type::DEFEAT_BOSS, 1);
            }
            onZombieDeath(zombie->getCenter());
        }
    }

    mZombies.erase(
        std::remove_if(mZombies.begin(), mZombies.end(),
                       [](const std::unique_ptr<Zombie>& z) { return !z || !z->isActive(); }),
        mZombies.end()
    );

    // Wave spawning logic
    if (mWaveInProgress) {
        if (mZombiesRemainingInWave > 0) {
            mWaveSpawnTimer += dt;
            if (mWaveSpawnTimer >= 0.8f) {
                mWaveSpawnTimer = 0.0f;
                spawnNextWaveZombie();
            }
        } else if (mZombies.empty()) {
            // Wave cleared!
            mWaveInProgress = false;
            mBetweenWaveTimer = 0.0f;
            LOGI("Wave %d cleared!", mCurrentWave);
        }
    } else {
        // Between waves
        mBetweenWaveTimer += dt;
        if (mBetweenWaveTimer >= 3.0f) {
            startNextWave();
        }
    }

    // Mission objectives check
    checkMissionObjectives();
}

void GameWorld::checkCollisions() {
    // 1. Projectiles vs Zombies
    for (auto& proj : mProjectiles) {
        if (!proj.isActive()) continue;

        for (auto& zombie : mZombies) {
            if (!zombie || !zombie->isActive()) continue;

            if (CollisionSystem::checkProjectileEntity(proj, *zombie)) {
                zombie->takeDamage(proj.getDamage());
                proj.setActive(false);
                break;
            }
        }
    }

    // 2. Projectiles vs Walls
    for (auto& proj : mProjectiles) {
        if (!proj.isActive()) continue;
        if (!mTileMap.isWalkable(proj.getPosition())) {
            proj.setActive(false);
        }
    }

    // 3. Zombies vs Player Attack
    for (auto& zombie : mZombies) {
        if (!zombie || !zombie->isActive()) continue;
        zombie->checkAndExecuteAttack(mPlayer);
    }

    // 4. Player vs Pickups
    Engine::Rect playerBounds = mPlayer.getBounds();
    for (auto& pickup : mPickups) {
        if (!pickup.isActive()) continue;

        if (playerBounds.intersects(pickup.getBounds())) {
            pickup.apply(mPlayer);
            Engine::AudioManager::getInstance().playSound(Engine::SoundId::PICKUP);
        }
    }
}

void GameWorld::onZombieDeath(const Engine::Vec2& position) {
    mZombiesKilled++;
    Engine::AudioManager::getInstance().playSound(Engine::SoundId::ZOMBIE_DEATH);
    mMissionManager.updateObjective(MissionObjective::Type::KILL_ZOMBIES, 1);

    float r = Engine::randomFloat(0.0f, 1.0f);
    if (r < 0.25f) {
        spawnPickup(PickupType::HEALTH_PACK, position, 25);
    } else if (r < 0.65f) {
        spawnPickup(PickupType::AMMO_PISTOL, position, 20);
    } else {
        spawnPickup(PickupType::COINS, position, Engine::randomInt(10, 40));
    }
}

void GameWorld::checkMissionObjectives() {
    // Check if player reaches an exit point
    Engine::Vec2 playerCenter = mPlayer.getCenter();
    bool atExit = false;
    for (const auto& exit : mTileMap.getExitPoints()) {
        if (playerCenter.distance(exit) <= 60.0f) {
            atExit = true;
            mMissionManager.updateObjective(MissionObjective::Type::REACH_EXIT, 1);
            break;
        }
    }

    if (mMissionManager.areAllObjectivesComplete()) {
        mObjectiveComplete = true;
        if (atExit) {
            mMissionComplete = true;
            LOGI("Mission Complete! %s conquered!", mMissionManager.getCurrentLevel().name.c_str());
        }
    }
}

void GameWorld::render(Engine::Renderer& renderer) {
    renderer.setCamera(mCameraPos.x, mCameraPos.y, mCameraZoom);

    // 1. Tilemap
    mTileMap.render(renderer);

    // 2. Pickups
    for (auto& pickup : mPickups) {
        pickup.render(renderer);
    }

    // 3. Projectiles
    for (auto& proj : mProjectiles) {
        proj.render(renderer);
    }

    // 4. Zombies
    for (auto& zombie : mZombies) {
        if (zombie) {
            zombie->render(renderer);
        }
    }

    // 5. Player
    mPlayer.render(renderer);
}

} // namespace Game
