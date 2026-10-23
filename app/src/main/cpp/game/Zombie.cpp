#include "Zombie.h"
#include "Player.h"
#include "AudioManager.h"
#include <algorithm>

namespace Game {

Zombie::Zombie(ZombieType type, const Engine::Vec2& position, const Engine::Vec2& size,
               float health, float speed, float damage, float detectionRange,
               float attackRange, float attackCooldown)
    : Entity(position, size, health),
      mType(type),
      mDetectionRange(detectionRange),
      mAttackRange(attackRange),
      mAttackDamage(damage),
      mAttackCooldown(attackCooldown),
      mMovementSpeed(speed) {
    mTargetPosition = position;
}

std::unique_ptr<Zombie> Zombie::createZombie(ZombieType type, const Engine::Vec2& position) {
    switch (type) {
        case ZombieType::NORMAL: {
            auto z = std::make_unique<Zombie>(type, position, Engine::Vec2(32.0f, 32.0f),
                                              60.0f, 80.0f, 10.0f, 400.0f, 40.0f, 1.0f);
            z->setColor(0.75f, 0.15f, 0.15f, 1.0f); // Dark red
            return z;
        }

        case ZombieType::FAST: {
            auto z = std::make_unique<Zombie>(type, position, Engine::Vec2(28.0f, 28.0f),
                                              30.0f, 180.0f, 8.0f, 500.0f, 35.0f, 0.6f);
            z->setColor(0.95f, 0.40f, 0.10f, 1.0f); // Orange-red
            return z;
        }

        case ZombieType::TANK: {
            auto z = std::make_unique<Zombie>(type, position, Engine::Vec2(48.0f, 48.0f),
                                              200.0f, 50.0f, 25.0f, 350.0f, 50.0f, 1.5f);
            z->setColor(0.45f, 0.10f, 0.55f, 1.0f); // Dark purple
            return z;
        }

        case ZombieType::ELITE: {
            auto z = std::make_unique<Zombie>(type, position, Engine::Vec2(36.0f, 36.0f),
                                              120.0f, 120.0f, 18.0f, 600.0f, 45.0f, 0.8f);
            z->setColor(0.15f, 0.25f, 0.85f, 1.0f); // Dark blue
            return z;
        }

        case ZombieType::BOSS: {
            auto z = std::make_unique<Zombie>(type, position, Engine::Vec2(80.0f, 80.0f),
                                              500.0f, 70.0f, 35.0f, 800.0f, 65.0f, 2.0f);
            z->setColor(0.10f, 0.10f, 0.12f, 1.0f); // Black with red details
            return z;
        }
    }

    return nullptr;
}

void Zombie::switchState(AIState newState) {
    mAIState = newState;
    mStateTimer = 0.0f;
}

void Zombie::update(float dt) {
    if (!mActive) return;

    if (mAttackTimer > 0.0f) {
        mAttackTimer -= dt;
        if (mAttackTimer < 0.0f) {
            mAttackTimer = 0.0f;
        }
    }

    if (mStaggerTimer > 0.0f) {
        mStaggerTimer -= dt;
        if (mStaggerTimer <= 0.0f) {
            mStaggerTimer = 0.0f;
            if (mAIState == AIState::STAGGER) {
                switchState(AIState::CHASE);
            }
        }
    }

    mStateTimer += dt;
    Entity::update(dt);
}

void Zombie::updateAI(const Engine::Vec2& playerCenter, float dt) {
    if (!mActive || mAIState == AIState::DEAD) {
        return;
    }

    Engine::Vec2 myCenter = getCenter();
    float distToPlayer = myCenter.distance(playerCenter);

    switch (mAIState) {
        case AIState::IDLE: {
            mVelocity = Engine::Vec2(0.0f, 0.0f);
            if (distToPlayer <= mDetectionRange) {
                switchState(AIState::CHASE);
            } else if (mStateTimer > 3.0f) {
                // Occasionally wander
                float angle = Engine::randomFloat(0.0f, Engine::TWO_PI);
                mPatrolDirection = Engine::Vec2::fromAngle(angle);
                switchState(AIState::PATROL);
            }
            break;
        }

        case AIState::PATROL: {
            mVelocity = mPatrolDirection * (mMovementSpeed * 0.4f);
            if (distToPlayer <= mDetectionRange) {
                switchState(AIState::CHASE);
            } else if (mStateTimer > 2.5f) {
                switchState(AIState::IDLE);
            }
            break;
        }

        case AIState::CHASE: {
            if (distToPlayer <= mAttackRange) {
                switchState(AIState::ATTACK);
                mVelocity = Engine::Vec2(0.0f, 0.0f);
            } else {
                Engine::Vec2 dir = (playerCenter - myCenter).normalized();
                mVelocity = dir * mMovementSpeed;
            }
            break;
        }

        case AIState::ATTACK: {
            mVelocity = Engine::Vec2(0.0f, 0.0f);
            if (distToPlayer > mAttackRange * 1.3f) {
                switchState(AIState::CHASE);
            }
            break;
        }

        case AIState::STAGGER: {
            mVelocity = Engine::Vec2(0.0f, 0.0f);
            break;
        }

        case AIState::DEAD: {
            mVelocity = Engine::Vec2(0.0f, 0.0f);
            mActive = false;
            break;
        }
    }
}

bool Zombie::checkAndExecuteAttack(Player& player) {
    if (!mActive || mAIState == AIState::DEAD || mAIState == AIState::STAGGER) {
        return false;
    }

    if (mAttackTimer <= 0.0f) {
        float dist = getCenter().distance(player.getCenter());
        if (dist <= mAttackRange) {
            player.takeDamage(mAttackDamage);
            mAttackTimer = mAttackCooldown;
            return true;
        }
    }
    return false;
}

void Zombie::takeDamage(float damage) {
    if (!mActive) return;

    mHealth -= damage;
    Engine::AudioManager::getInstance().playSound(Engine::SoundId::ZOMBIE_HIT);

    if (mHealth <= 0.0f) {
        mHealth = 0.0f;
        mActive = false;
        mAIState = AIState::DEAD;
        Engine::AudioManager::getInstance().playSound(Engine::SoundId::ZOMBIE_DEATH);
    } else {
        // Stagger when taking heavy damage or boss with small chance
        if (damage >= 20.0f && mType != ZombieType::BOSS) {
            mStaggerTimer = 0.25f;
            switchState(AIState::STAGGER);
        }
    }
}

void Zombie::render(Engine::Renderer& renderer) {
    if (!mActive) return;

    if (mType == ZombieType::BOSS) {
        // Red border outline for BOSS
        float border = 3.0f;
        renderer.drawRect(mPosition.x - border, mPosition.y - border,
                          mSize.x + border * 2.0f, mSize.y + border * 2.0f,
                          0.9f, 0.1f, 0.1f, 1.0f);
    }

    // Body
    renderer.drawRect(mPosition.x, mPosition.y, mSize.x, mSize.y,
                      mColorR, mColorG, mColorB, mColorA);

    // Health bar above zombie
    if (mHealth < mMaxHealth) {
        float barW = mSize.x;
        float barH = 4.0f;
        float barX = mPosition.x;
        float barY = mPosition.y - 8.0f;
        float healthPct = mHealth / mMaxHealth;

        // Background
        renderer.drawRect(barX, barY, barW, barH, 0.2f, 0.2f, 0.2f, 0.8f);
        // Foreground
        renderer.drawRect(barX, barY, barW * healthPct, barH, 0.9f, 0.1f, 0.1f, 0.9f);
    }
}

} // namespace Game
