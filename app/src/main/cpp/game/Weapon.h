#pragma once

#include "MathUtils.h"
#include <string>
#include <vector>
#include <memory>

namespace Game {

enum class WeaponType {
    KNIFE,
    PISTOL,
    ASSAULT_RIFLE,
    SHOTGUN,
    SNIPER,
    LMG
};

struct ProjectileData {
    Engine::Vec2 origin;
    Engine::Vec2 direction;
    float speed = 800.0f;
    float damage = 20.0f;
    float range = 500.0f;
};

struct WeaponData {
    std::string name;
    float damage = 20.0f;
    float fireRate = 3.0f;         // Shots per second
    float range = 500.0f;
    float spread = 3.0f;           // Total spread cone in degrees
    int magSize = 12;              // -1 for infinite
    float reloadTime = 1.5f;
    float projectileSpeed = 800.0f;
    bool isAutomatic = false;
    int pelletCount = 1;
    int maxReserve = 120;
};

class Weapon {
public:
    Weapon(WeaponType type, const WeaponData& data);
    ~Weapon() = default;

    static std::unique_ptr<Weapon> createWeapon(WeaponType type);

    std::vector<ProjectileData> tryFire(const Engine::Vec2& origin, const Engine::Vec2& direction);
    void reload();
    void update(float dt);
    void addAmmo(int amount);

    WeaponType getType() const { return mType; }
    const WeaponData& getData() const { return mData; }
    int getCurrentAmmo() const { return mCurrentAmmo; }
    int getReserveAmmo() const { return mReserveAmmo; }
    bool isReloading() const { return mIsReloading; }
    float getReloadProgress() const;
    bool canFire() const;

private:
    WeaponType mType;
    WeaponData mData;

    int mCurrentAmmo = 0;
    int mReserveAmmo = 0;
    float mFireCooldown = 0.0f;
    float mReloadTimer = 0.0f;
    bool mIsReloading = false;
};

} // namespace Game
