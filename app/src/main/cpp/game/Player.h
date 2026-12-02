#pragma once

#include "Entity.h"
#include "Weapon.h"
#include <vector>
#include <memory>

namespace Game {

class Player : public Entity {
public:
    static constexpr float NORMAL_SPEED = 200.0f;
    static constexpr float SPRINT_SPEED = 350.0f;
    static constexpr float STAMINA_DRAIN_RATE = 20.0f;
    static constexpr float STAMINA_REGEN_RATE = 10.0f;
    static constexpr float INVULNERABILITY_DURATION = 0.5f;
    static constexpr size_t MAX_WEAPONS = 3;

    Player(const Engine::Vec2& position = Engine::Vec2(200.0f, 200.0f));
    ~Player() override = default;

    // Non-copyable (owns unique_ptrs), movable
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;
    Player(Player&&) = default;
    Player& operator=(Player&&) = default;

    void update(float dt) override;
    void render(Engine::Renderer& renderer) override;
    void takeDamage(float damage) override;

    void move(const Engine::Vec2& direction, bool sprint, float dt);
    std::vector<ProjectileData> shoot();
    void reload();
    void switchWeapon(int index);
    void switchNextWeapon();
    bool addWeapon(std::unique_ptr<Weapon> weapon);

    void setAimDirection(const Engine::Vec2& dir);
    const Engine::Vec2& getFacingDirection() const { return mFacingDirection; }

    Weapon* getCurrentWeapon() const;
    int getCurrentWeaponIndex() const { return mCurrentWeaponIndex; }
    size_t getWeaponCount() const { return mWeapons.size(); }

    float getStamina() const { return mStamina; }
    float getMaxStamina() const { return mMaxStamina; }
    bool isSprinting() const { return mIsSprinting; }

    int getCoins() const { return mCoins; }
    void addCoins(int amount) { mCoins += amount; }

    void heal(float amount);
    bool addAmmoToFirearms(int amount);

    void setCharacterType(int type) { mCharacterType = type; }
    int getCharacterType() const { return mCharacterType; }

    void triggerMuzzleFlash() { mMuzzleFlashTimer = 0.08f; }

private:
    float mStamina = 100.0f;
    float mMaxStamina = 100.0f;
    bool mIsSprinting = false;

    float mInvulnerabilityTimer = 0.0f;
    int mCoins = 0;
    int mCharacterType = 0; // 0 = Vikram (Commando), 1 = Priya (Spec-Ops)
    float mWalkAnimTimer = 0.0f;
    float mMuzzleFlashTimer = 0.0f;

    Engine::Vec2 mFacingDirection{1.0f, 0.0f};

    std::vector<std::unique_ptr<Weapon>> mWeapons;
    int mCurrentWeaponIndex = 0;
};

} // namespace Game
