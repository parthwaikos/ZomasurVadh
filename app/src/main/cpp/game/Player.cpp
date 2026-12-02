#include "Player.h"
#include "AudioManager.h"
#include "TextureManager.h"
#include <algorithm>
#include <cmath>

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

    // Walk animation timer
    if (mVelocity.lengthSquared() > 1.0f) {
        mWalkAnimTimer += dt * (mIsSprinting ? 12.0f : 8.0f);
    } else {
        mWalkAnimTimer = 0.0f;
    }

    // Muzzle flash decay
    if (mMuzzleFlashTimer > 0.0f) {
        mMuzzleFlashTimer -= dt;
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

    auto projs = current->tryFire(spawnPos, mFacingDirection);
    if (!projs.empty()) {
        triggerMuzzleFlash();
    }
    return projs;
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

bool Player::addAmmoToFirearms(int amount) {
    if (!mActive || amount <= 0) return false;
    bool addedAny = false;
    for (auto& weapon : mWeapons) {
        if (!weapon) continue;
        const auto& data = weapon->getData();
        if (data.magSize == -1) continue; // Skip melee knife

        if (weapon->getReserveAmmo() < data.maxReserve) {
            weapon->addAmmo(amount);
            addedAny = true;
        }
        // Auto-reload if magazine is empty and reserve now has ammo
        if (weapon->getCurrentAmmo() == 0 && weapon->getReserveAmmo() > 0 && !weapon->isReloading()) {
            weapon->reload();
        }
    }
    return addedAny;
}

void Player::render(Engine::Renderer& renderer) {
    if (!mActive) return;

    // Flash alpha if invulnerable
    float alpha = 1.0f;
    if (mInvulnerabilityTimer > 0.0f) {
        alpha = (static_cast<int>(mInvulnerabilityTimer * 20.0f) % 2 == 0) ? 0.3f : 1.0f;
    }

    Engine::Vec2 center = getCenter();
    float angleRad = std::atan2(mFacingDirection.y, mFacingDirection.x);

    // 1. Flashlight Cone illuminating dark street ahead (atmospheric horror)
    renderer.drawLightCone(center.x, center.y, angleRad, 0.75f, 340.0f, 1.0f, 0.95f, 0.85f, 0.45f);
    renderer.drawLight(center.x, center.y, 80.0f, 1.0f, 0.92f, 0.75f, 0.35f);

    // 2. Select Character Sprite & Walk Frame
    int walkFrame = 0;
    if (mVelocity.lengthSquared() > 1.0f) {
        walkFrame = (static_cast<int>(mWalkAnimTimer) % 2 == 0) ? 1 : 2;
    }

    Engine::SpriteId spriteId = Engine::SpriteId::CHAR_VIKRAM_IDLE;
    if (mCharacterType == 0) { // Vikram
        if (walkFrame == 1) spriteId = Engine::SpriteId::CHAR_VIKRAM_WALK1;
        else if (walkFrame == 2) spriteId = Engine::SpriteId::CHAR_VIKRAM_WALK2;
        else spriteId = Engine::SpriteId::CHAR_VIKRAM_IDLE;
    } else { // Priya
        if (walkFrame == 1) spriteId = Engine::SpriteId::CHAR_PRIYA_WALK1;
        else if (walkFrame == 2) spriteId = Engine::SpriteId::CHAR_PRIYA_WALK2;
        else spriteId = Engine::SpriteId::CHAR_PRIYA_IDLE;
    }

    // Drop shadow
    renderer.drawCircle(center.x + 3.0f, center.y + 4.0f, 18.0f, 0.0f, 0.0f, 0.0f, 0.40f * alpha, 16);

    // 3. Render Human Survivor Character
    Engine::TextureManager::getInstance().drawSprite(renderer, spriteId, center.x, center.y, 52.0f, 52.0f,
                                                     angleRad, 1.0f, 1.0f, 1.0f, alpha);

    // 4. Muzzle Flash & Shell Ejection
    float gunTipX = center.x + std::cos(angleRad) * 28.0f;
    float gunTipY = center.y + std::sin(angleRad) * 28.0f;

    if (mMuzzleFlashTimer > 0.0f) {
        Engine::TextureManager::getInstance().drawSprite(renderer, Engine::SpriteId::VFX_MUZZLE_FLASH,
                                                         gunTipX, gunTipY, 32.0f, 32.0f, angleRad);
        renderer.drawLight(gunTipX, gunTipY, 140.0f, 1.0f, 0.8f, 0.2f, 0.9f);
    }

    // 5. Tactical Aim Laser Indicator (subtle red beam)
    renderer.drawLine(gunTipX, gunTipY, gunTipX + std::cos(angleRad) * 160.0f, gunTipY + std::sin(angleRad) * 160.0f,
                      1.0f, 0.15f, 0.15f, 0.35f * alpha, 1.5f);
}

} // namespace Game
