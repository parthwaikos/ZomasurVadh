#include "Player.h"
#include "AudioManager.h"
#include <algorithm>

namespace Game {

Player::Player(const Engine::Vec2& position)
    : Entity(position, Engine::Vec2(36.0f, 36.0f), 100.0f) {
    setColor(0.2f, 0.85f, 0.3f, 1.0f);

    // Initial loadout: Pistol and Combat Knife
    mWeapons.push_back(Weapon::createWeapon(WeaponType::PISTOL));
    mWeapons.push_back(Weapon::createWeapon(WeaponType::KNIFE));
    mCurrentWeaponIndex = 0;
}

void Player::update(float dt) {
    if (!mActive) return;

    // Handle invulnerability cooldown
    if (mInvulnerabilityTimer > 0.0f) {
        mInvulnerabilityTimer -= dt;
        if (mInvulnerabilityTimer < 0.0f) {
            mInvulnerabilityTimer = 0.0f;
        }
    }

    // Handle stamina
    if (mIsSprinting) {
        mStamina -= STAMINA_DRAIN_RATE * dt;
        if (mStamina <= 0.0f) {
            mStamina = 0.0f;
            mIsSprinting = false;
        }
    } else {
        mStamina += STAMINA_REGEN_RATE * dt;
        if (mStamina > mMaxStamina) {
            mStamina = mMaxStamina;
        }
    }

    // Update weapons
    for (auto& weapon : mWeapons) {
        if (weapon) {
            weapon->update(dt);
        }
    }

    Entity::update(dt);
}

void Player::move(const Engine::Vec2& direction, bool sprint, float dt) {
    if (!mActive) return;

    float len = direction.length();
    if (len > 0.001f) {
        Engine::Vec2 norm = direction / len;
        mIsSprinting = sprint && (mStamina > 0.0f);
        float currentSpeed = mIsSprinting ? SPRINT_SPEED : NORMAL_SPEED;
        mVelocity = norm * currentSpeed;

        // If no aim input, face movement direction
        if (mFacingDirection.lengthSquared() < 0.001f) {
            mFacingDirection = norm;
        }
    } else {
        mVelocity = Engine::Vec2(0.0f, 0.0f);
        mIsSprinting = false;
    }
}

void Player::setAimDirection(const Engine::Vec2& dir) {
    if (dir.lengthSquared() > 0.001f) {
        mFacingDirection = dir.normalized();
    }
}

std::vector<ProjectileData> Player::shoot() {
    if (!mActive) return {};

    Weapon* current = getCurrentWeapon();
    if (!current) return {};

    Engine::Vec2 center = getCenter();
    Engine::Vec2 barrelOffset = mFacingDirection * (mSize.x * 0.6f);
    Engine::Vec2 spawnPos = center + barrelOffset;

    return current->tryFire(spawnPos, mFacingDirection);
}

void Player::reload() {
    Weapon* current = getCurrentWeapon();
    if (current) {
        current->reload();
    }
}

void Player::switchWeapon(int index) {
    if (index >= 0 && index < static_cast<int>(mWeapons.size())) {
        mCurrentWeaponIndex = index;
        Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
    }
}

void Player::switchNextWeapon() {
    if (mWeapons.empty()) return;
    mCurrentWeaponIndex = (mCurrentWeaponIndex + 1) % static_cast<int>(mWeapons.size());
    Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
}

bool Player::addWeapon(std::unique_ptr<Weapon> weapon) {
    if (!weapon) return false;

    // Check if player already has this weapon type, add ammo instead
    for (auto& w : mWeapons) {
        if (w && w->getType() == weapon->getType()) {
            w->addAmmo(weapon->getData().magSize * 2);
            return true;
        }
    }

    if (mWeapons.size() < MAX_WEAPONS) {
        mWeapons.push_back(std::move(weapon));
        mCurrentWeaponIndex = static_cast<int>(mWeapons.size() - 1);
        return true;
    }

    // Replace current weapon if inventory is full
    mWeapons[mCurrentWeaponIndex] = std::move(weapon);
    return true;
}

Weapon* Player::getCurrentWeapon() const {
    if (mCurrentWeaponIndex >= 0 && mCurrentWeaponIndex < static_cast<int>(mWeapons.size())) {
        return mWeapons[mCurrentWeaponIndex].get();
    }
    return nullptr;
}

void Player::takeDamage(float damage) {
    if (!mActive || mInvulnerabilityTimer > 0.0f) {
        return;
    }

    mHealth -= damage;
    mInvulnerabilityTimer = INVULNERABILITY_DURATION;
    Engine::AudioManager::getInstance().playSound(Engine::SoundId::PLAYER_HIT);

    if (mHealth <= 0.0f) {
        mHealth = 0.0f;
        mActive = false;
    }
}

void Player::heal(float amount) {
    if (!mActive) return;
    mHealth = std::min(mHealth + amount, mMaxHealth);
}

void Player::render(Engine::Renderer& renderer) {
    if (!mActive) return;

    // Flash alpha if invulnerable
    float alpha = 1.0f;
    if (mInvulnerabilityTimer > 0.0f) {
        alpha = (static_cast<int>(mInvulnerabilityTimer * 20.0f) % 2 == 0) ? 0.3f : 1.0f;
    }

    // Body (green rectangle)
    renderer.drawRect(mPosition.x, mPosition.y, mSize.x, mSize.y,
                      mColorR, mColorG, mColorB, alpha);

    // Aim indicator line
    Engine::Vec2 center = getCenter();
    Engine::Vec2 aimEnd = center + mFacingDirection * 28.0f;
    renderer.drawLine(center.x, center.y, aimEnd.x, aimEnd.y,
                      1.0f, 1.0f, 0.4f, alpha, 3.0f);
}

} // namespace Game
