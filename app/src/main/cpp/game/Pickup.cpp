#include "Pickup.h"
#include "Player.h"
#include "AudioManager.h"
#include "TextureManager.h"
#include <cmath>

namespace Game {

Pickup::Pickup(PickupType type, const Engine::Vec2& position, int amount, WeaponType weaponType)
    : mPosition(position), mType(type), mAmount(amount),
      mWeaponType(weaponType), mActive(true), mBobTimer(0.0f) {
}

void Pickup::update(float dt) {
    if (!mActive) return;
    mBobTimer += dt;
}

bool Pickup::apply(Player& player) {
    if (!mActive) return false;

    bool collected = false;
    switch (mType) {
        case PickupType::HEALTH_PACK:
            if (player.getHealth() < player.getMaxHealth()) {
                player.heal(static_cast<float>(mAmount));
                collected = true;
            }
            break;

        case PickupType::AMMO_PISTOL:
        case PickupType::AMMO_RIFLE:
        case PickupType::AMMO_SHOTGUN:
        case PickupType::AMMO_SNIPER:
        case PickupType::AMMO_LMG: {
            Weapon* current = player.getCurrentWeapon();
            if (current) {
                current->addAmmo(mAmount);
                collected = true;
            }
            break;
        }

        case PickupType::COINS:
            player.addCoins(mAmount);
            collected = true;
            break;

        case PickupType::WEAPON_PICKUP:
            collected = player.addWeapon(Weapon::createWeapon(mWeaponType));
            break;
    }

    if (collected) {
        mActive = false;
        Engine::AudioManager::getInstance().playSound(Engine::SoundId::PICKUP);
    }

    return collected;
}

Engine::Rect Pickup::getBounds() const {
    return Engine::Rect(mPosition.x, mPosition.y, 20.0f, 20.0f);
}

void Pickup::render(Engine::Renderer& renderer) {
    if (!mActive) return;

    float offsetY = std::sin(mBobTimer * 5.0f) * 4.0f;
    float cx = mPosition.x + 12.0f;
    float cy = mPosition.y + 12.0f + offsetY;
    auto& tm = Engine::TextureManager::getInstance();

    // Drop shadow
    renderer.drawCircle(cx, mPosition.y + 18.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.35f, 12);

    switch (mType) {
        case PickupType::HEALTH_PACK:
            tm.drawSprite(renderer, Engine::SpriteId::ICON_MEDKIT, cx, cy, 28.0f, 28.0f);
            renderer.drawLight(cx, cy, 35.0f, 0.2f, 0.9f, 0.3f, 0.35f);
            break;

        case PickupType::AMMO_PISTOL:
        case PickupType::AMMO_RIFLE:
        case PickupType::AMMO_SHOTGUN:
        case PickupType::AMMO_SNIPER:
        case PickupType::AMMO_LMG:
            tm.drawSprite(renderer, Engine::SpriteId::ICON_AMMO_CRATE, cx, cy, 28.0f, 28.0f);
            renderer.drawLight(cx, cy, 35.0f, 0.9f, 0.8f, 0.2f, 0.35f);
            break;

        case PickupType::COINS:
            renderer.drawCircle(cx, cy, 9.0f, 1.0f, 0.85f, 0.15f, 1.0f, 14);
            renderer.drawCircle(cx, cy, 6.0f, 1.0f, 0.95f, 0.40f, 1.0f, 12);
            renderer.drawLight(cx, cy, 30.0f, 1.0f, 0.85f, 0.2f, 0.40f);
            break;

        case PickupType::WEAPON_PICKUP:
            tm.drawSprite(renderer, Engine::SpriteId::ICON_AMMO_CRATE, cx, cy, 32.0f, 32.0f);
            renderer.drawLight(cx, cy, 45.0f, 0.4f, 0.7f, 1.0f, 0.50f);
            break;
    }
}

} // namespace Game
