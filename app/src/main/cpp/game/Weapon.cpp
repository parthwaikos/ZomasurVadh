#include "Weapon.h"
#include "AudioManager.h"
#include <algorithm>
#include <cmath>

namespace Game {

Weapon::Weapon(WeaponType type, const WeaponData& data)
    : mType(type), mData(data), mCurrentAmmo(data.magSize), mReserveAmmo(data.maxReserve) {
}

std::unique_ptr<Weapon> Weapon::createWeapon(WeaponType type) {
    WeaponData data;
    switch (type) {
        case WeaponType::KNIFE:
            data.name = "Combat Knife";
            data.damage = 35.0f;
            data.range = 60.0f;
            data.fireRate = 2.0f;
            data.spread = 0.0f;
            data.magSize = -1;
            data.reloadTime = 0.0f;
            data.projectileSpeed = 1000.0f;
            data.isAutomatic = false;
            data.pelletCount = 1;
            data.maxReserve = 0;
            break;

        case WeaponType::PISTOL:
            data.name = "Pistol 9mm";
            data.damage = 20.0f;
            data.range = 500.0f;
            data.fireRate = 3.0f;
            data.spread = 3.0f;
            data.magSize = 12;
            data.reloadTime = 1.5f;
            data.projectileSpeed = 900.0f;
            data.isAutomatic = false;
            data.pelletCount = 1;
            data.maxReserve = 72;
            break;

        case WeaponType::ASSAULT_RIFLE:
            data.name = "Assault Rifle";
            data.damage = 15.0f;
            data.range = 600.0f;
            data.fireRate = 8.0f;
            data.spread = 5.0f;
            data.magSize = 30;
            data.reloadTime = 2.0f;
            data.projectileSpeed = 1000.0f;
            data.isAutomatic = true;
            data.pelletCount = 1;
            data.maxReserve = 180;
            break;

        case WeaponType::SHOTGUN:
            data.name = "Pump Shotgun";
            data.damage = 12.0f; // 12 damage per pellet x 6 pellets = 72
            data.range = 300.0f;
            data.fireRate = 1.2f;
            data.spread = 20.0f;
            data.magSize = 6;
            data.reloadTime = 2.5f;
            data.projectileSpeed = 850.0f;
            data.isAutomatic = false;
            data.pelletCount = 6;
            data.maxReserve = 36;
            break;

        case WeaponType::SNIPER:
            data.name = "Sniper Rifle";
            data.damage = 80.0f;
            data.range = 1200.0f;
            data.fireRate = 0.8f;
            data.spread = 1.0f;
            data.magSize = 5;
            data.reloadTime = 3.0f;
            data.projectileSpeed = 1600.0f;
            data.isAutomatic = false;
            data.pelletCount = 1;
            data.maxReserve = 25;
            break;

        case WeaponType::LMG:
            data.name = "Light Machine Gun";
            data.damage = 12.0f;
            data.range = 500.0f;
            data.fireRate = 12.0f;
            data.spread = 8.0f;
            data.magSize = 100;
            data.reloadTime = 4.0f;
            data.projectileSpeed = 950.0f;
            data.isAutomatic = true;
            data.pelletCount = 1;
            data.maxReserve = 300;
            break;
    }

    return std::make_unique<Weapon>(type, data);
}

bool Weapon::canFire() const {
    if (mIsReloading) return false;
    if (mFireCooldown > 0.0f) return false;
    if (mData.magSize != -1 && mCurrentAmmo <= 0) return false;
    return true;
}

std::vector<ProjectileData> Weapon::tryFire(const Engine::Vec2& origin, const Engine::Vec2& direction) {
    std::vector<ProjectileData> projectiles;

    if (mIsReloading) {
        return projectiles;
    }

    if (mData.magSize != -1 && mCurrentAmmo <= 0) {
        reload();
        return projectiles;
    }

    if (mFireCooldown > 0.0f) {
        return projectiles;
    }

    if (mData.magSize != -1) {
        mCurrentAmmo--;
    }

    mFireCooldown = (mData.fireRate > 0.0f) ? (1.0f / mData.fireRate) : 0.5f;

    Engine::AudioManager::getInstance().playSound(Engine::SoundId::SHOOT);

    Engine::Vec2 normDir = direction.normalized();
    if (normDir.lengthSquared() < 0.001f) {
        normDir = Engine::Vec2(1.0f, 0.0f);
    }

    float baseAngle = normDir.angle();
    float halfSpreadRad = Engine::degToRad(mData.spread * 0.5f);

    for (int i = 0; i < mData.pelletCount; ++i) {
        float angleOffset = 0.0f;
        if (mData.spread > 0.001f) {
            angleOffset = Engine::randomFloat(-halfSpreadRad, halfSpreadRad);
        }

        float finalAngle = baseAngle + angleOffset;
        Engine::Vec2 finalDir = Engine::Vec2::fromAngle(finalAngle);

        ProjectileData proj;
        proj.origin = origin;
        proj.direction = finalDir;
        proj.speed = mData.projectileSpeed;
        proj.damage = mData.damage;
        proj.range = mData.range;

        projectiles.push_back(proj);
    }

    return projectiles;
}

void Weapon::reload() {
    if (mData.magSize == -1) {
        return; // Knife cannot reload
    }

    if (mIsReloading) {
        return;
    }

    if (mCurrentAmmo >= mData.magSize) {
        return;
    }

    if (mReserveAmmo <= 0) {
        return;
    }

    mIsReloading = true;
    mReloadTimer = mData.reloadTime;
    Engine::AudioManager::getInstance().playSound(Engine::SoundId::RELOAD);
}

void Weapon::update(float dt) {
    if (mFireCooldown > 0.0f) {
        mFireCooldown -= dt;
        if (mFireCooldown < 0.0f) {
            mFireCooldown = 0.0f;
        }
    }

    if (mIsReloading) {
        mReloadTimer -= dt;
        if (mReloadTimer <= 0.0f) {
            mIsReloading = false;
            mReloadTimer = 0.0f;

            int needed = mData.magSize - mCurrentAmmo;
            int toLoad = std::min(needed, mReserveAmmo);
            mCurrentAmmo += toLoad;
            mReserveAmmo -= toLoad;
        }
    }
}

void Weapon::addAmmo(int amount) {
    if (mData.magSize == -1) return;
    mReserveAmmo = std::min(mReserveAmmo + amount, mData.maxReserve);
}

float Weapon::getReloadProgress() const {
    if (!mIsReloading || mData.reloadTime <= 0.0f) {
        return 0.0f;
    }
    return 1.0f - (mReloadTimer / mData.reloadTime);
}

} // namespace Game
