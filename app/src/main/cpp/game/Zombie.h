#pragma once

#include "Entity.h"
#include <memory>

namespace Game {

class Player;

enum class ZombieType {
    NORMAL,
    FAST,
    TANK,
    ELITE,
    BOSS
};

enum class AIState {
    IDLE,
    PATROL,
    CHASE,
    ATTACK,
    STAGGER,
    DEAD
};

class Zombie : public Entity {
public:
    Zombie(ZombieType type, const Engine::Vec2& position, const Engine::Vec2& size,
           float health, float speed, float damage, float detectionRange,
           float attackRange, float attackCooldown);
    ~Zombie() override = default;

    static std::unique_ptr<Zombie> createZombie(ZombieType type, const Engine::Vec2& position);

    void update(float dt) override;
    void updateAI(const Engine::Vec2& playerCenter, float dt);
    void render(Engine::Renderer& renderer) override;
    void takeDamage(float damage) override;

    bool checkAndExecuteAttack(Player& player);

    ZombieType getType() const { return mType; }
    AIState getAIState() const { return mAIState; }
    float getAttackDamage() const { return mAttackDamage; }

private:
    void switchState(AIState newState);

    ZombieType mType;
    AIState mAIState = AIState::IDLE;
    float mStateTimer = 0.0f;

    float mDetectionRange = 400.0f;
    float mAttackRange = 40.0f;
    float mAttackDamage = 10.0f;
    float mAttackCooldown = 1.0f;
    float mAttackTimer = 0.0f;
    float mMovementSpeed = 80.0f;
    float mStaggerTimer = 0.0f;

    Engine::Vec2 mTargetPosition{0.0f, 0.0f};
    Engine::Vec2 mPatrolDirection{1.0f, 0.0f};
    float mWalkAnimTimer = 0.0f;
    float mFacingAngle = 0.0f;
};

} // namespace Game
