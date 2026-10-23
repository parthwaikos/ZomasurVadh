#pragma once

#include "MathUtils.h"
#include "Renderer.h"
#include "Weapon.h"

namespace Game {

class Player;

enum class PickupType {
    HEALTH_PACK,
    AMMO_PISTOL,
    AMMO_RIFLE,
    AMMO_SHOTGUN,
    AMMO_SNIPER,
    AMMO_LMG,
    COINS,
    WEAPON_PICKUP
};

class Pickup {
public:
    Pickup(PickupType type, const Engine::Vec2& position, int amount = 1,
           WeaponType weaponType = WeaponType::PISTOL);

    void update(float dt);
    void render(Engine::Renderer& renderer);
    bool apply(Player& player);

    bool isActive() const { return mActive; }
    void setActive(bool active) { mActive = active; }

    PickupType getType() const { return mType; }
    int getAmount() const { return mAmount; }
    const Engine::Vec2& getPosition() const { return mPosition; }
    Engine::Rect getBounds() const;

private:
    Engine::Vec2 mPosition;
    PickupType mType;
    int mAmount = 1;
    WeaponType mWeaponType = WeaponType::PISTOL;
    bool mActive = true;
    float mBobTimer = 0.0f;
};

} // namespace Game
