#include "Pickup.h"
#include "Player.h"
#include "AudioManager.h"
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

    float offsetY = std::sin(mBobTimer * 5.0f) * 3.0f;
    float y = mPosition.y + offsetY;

    switch (mType) {
        case PickupType::HEALTH_PACK: {
            // Bright green background
            renderer.drawRect(mPosition.x, y, 20.0f, 20.0f, 0.1f, 0.85f, 0.2f, 1.0f);
            // White cross inside
            renderer.drawRect(mPosition.x + 8.0f, y + 3.0f, 4.0f, 14.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            renderer.drawRect(mPosition.x + 3.0f, y + 8.0f, 14.0f, 4.0f, 1.0f, 1.0f, 1.0f, 1.0f);
            break;
        }

        case PickupType::AMMO_PISTOL:
        case PickupType::AMMO_RIFLE:
        case PickupType::AMMO_SHOTGUN:
        case PickupType::AMMO_SNIPER:
        case PickupType::AMMO_LMG: {
            // Ammo: yellow rect
            renderer.drawRect(mPosition.x, y, 18.0f, 14.0f, 0.95f, 0.85f, 0.1f, 1.0f);
            renderer.drawRect(mPosition.x + 3.0f, y + 3.0f, 12.0f, 8.0f, 0.5f, 0.4f, 0.05f, 1.0f);
            break;
        }

        case PickupType::COINS: {
            // Coins: gold circle
            renderer.drawCircle(mPosition.x + 10.0f, y + 10.0f, 8.0f, 1.0f, 0.82f, 0.1f, 1.0f, 12);
            renderer.drawCircle(mPosition.x + 10.0f, y + 10.0f, 5.0f, 0.85f, 0.65f, 0.05f, 1.0f, 10);
            break;
        }

        case PickupType::WEAPON_PICKUP: {
            // Weapon: white rect
            renderer.drawRect(mPosition.x, y, 26.0f, 14.0f, 0.95f, 0.95f, 0.95f, 1.0f);
            renderer.drawRect(mPosition.x + 2.0f, y + 2.0f, 22.0f, 10.0f, 0.3f, 0.3f, 0.35f, 1.0f);
            break;
        }
    }
}

} // namespace Game
