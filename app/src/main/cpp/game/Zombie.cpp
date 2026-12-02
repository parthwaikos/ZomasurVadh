#include "Zombie.h"
#include "Player.h"
#include "AudioManager.h"
#include "TextureManager.h"
#include <algorithm>
#include <cmath>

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

    if (mVelocity.lengthSquared() > 1.0f) {
        mWalkAnimTimer += dt * (mMovementSpeed > 100.0f ? 10.0f : 6.0f);
        mFacingAngle = std::atan2(mVelocity.y, mVelocity.x);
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
    if (!mActive || mAIState == AIState::DEAD) return;

    mHealth -= damage;
    Engine::AudioManager::getInstance().playSound(Engine::SoundId::ZOMBIE_HIT);

    if (mHealth <= 0.0f) {
        mHealth = 0.0f;
        mAIState = AIState::DEAD;
        // Keep mActive = true until GameWorld::update processes onZombieDeath() & mZombiesKilled++
    } else {
        // Stagger when taking heavy damage or boss with small chance
        if (damage >= 20.0f && mType != ZombieType::BOSS) {
            mStaggerTimer = 0.25f;
            switchState(AIState::STAGGER);
        }
    }
}

void Zombie::render(Engine::Renderer& renderer) {
    if (!mActive || mAIState == AIState::DEAD) return;

    Engine::Vec2 center = getCenter();
    auto& tm = Engine::TextureManager::getInstance();

    int walkFrame = (static_cast<int>(mWalkAnimTimer) % 2 == 0) ? 1 : 2;
    Engine::SpriteId spriteId = Engine::SpriteId::ZOMBIE_WALKER_WALK1;
    float spriteW = 50.0f;
    float spriteH = 50.0f;

    switch (mType) {
        case ZombieType::NORMAL:
            spriteId = (walkFrame == 1) ? Engine::SpriteId::ZOMBIE_WALKER_WALK1 : Engine::SpriteId::ZOMBIE_WALKER_WALK2;
            spriteW = 48.0f; spriteH = 48.0f;
            break;
        case ZombieType::FAST:
            spriteId = (walkFrame == 1) ? Engine::SpriteId::ZOMBIE_RUNNER_WALK1 : Engine::SpriteId::ZOMBIE_RUNNER_WALK2;
            spriteW = 42.0f; spriteH = 42.0f;
            break;
        case ZombieType::TANK:
            spriteId = (walkFrame == 1) ? Engine::SpriteId::ZOMBIE_SPITTER_WALK1 : Engine::SpriteId::ZOMBIE_SPITTER_WALK2;
            spriteW = 60.0f; spriteH = 60.0f;
            break;
        case ZombieType::ELITE:
            spriteId = (walkFrame == 1) ? Engine::SpriteId::ZOMBIE_ELITE_WALK1 : Engine::SpriteId::ZOMBIE_ELITE_WALK2;
            spriteW = 50.0f; spriteH = 50.0f;
            break;
        case ZombieType::BOSS:
            spriteId = (walkFrame == 1) ? Engine::SpriteId::ZOMBIE_BOSS_WALK1 : Engine::SpriteId::ZOMBIE_BOSS_WALK2;
            spriteW = 86.0f; spriteH = 86.0f;
            break;
    }

    // 1. Drop shadow
    renderer.drawCircle(center.x + 2.0f, center.y + 4.0f, spriteW * 0.35f, 0.0f, 0.0f, 0.0f, 0.40f, 16);

    // 2. Class-specific ground aura / glow
    if (mType == ZombieType::BOSS) {
        renderer.drawLight(center.x, center.y, 120.0f, 0.95f, 0.12f, 0.12f, 0.55f);
    } else if (mType == ZombieType::TANK) {
        // Toxic green radiation glow around bloated Tank Brute
        renderer.drawLight(center.x, center.y, 75.0f, 0.2f, 0.95f, 0.3f, 0.35f);
    } else if (mType == ZombieType::ELITE) {
        // Violet cyber-infection aura around Stalker
        renderer.drawLight(center.x, center.y, 70.0f, 0.6f, 0.25f, 0.95f, 0.35f);
    } else if (mType == ZombieType::FAST) {
        // Fiery orange rush aura around Runner
        renderer.drawLight(center.x, center.y, 50.0f, 0.95f, 0.45f, 0.1f, 0.22f);
    }

    // 3. Render animated zombie sprite
    float hitAlpha = (mStaggerTimer > 0.0f) ? 0.6f : 1.0f;
    float hitR = (mStaggerTimer > 0.0f) ? 1.5f : 1.0f;
    tm.drawSprite(renderer, spriteId, center.x, center.y, spriteW, spriteH, mFacingAngle, hitR, 1.0f, 1.0f, hitAlpha);

    // 4. Overhead Class Tag & Tactical Health Bar
    float barW = spriteW * 0.9f;
    float barH = 5.0f;
    float barX = center.x - barW * 0.5f;
    float barY = center.y - spriteH * 0.58f;

    if (mType == ZombieType::FAST) {
        renderer.drawTextWithShadow("RUNNER", center.x, barY - 12.0f, 1.15f, 1.0f, 0.55f, 0.2f, 0.9f, true, 1.0f);
    } else if (mType == ZombieType::TANK) {
        renderer.drawTextWithShadow("BRUTE", center.x, barY - 12.0f, 1.25f, 0.35f, 1.0f, 0.4f, 0.95f, true, 1.0f);
    } else if (mType == ZombieType::ELITE) {
        renderer.drawTextWithShadow("STALKER", center.x, barY - 12.0f, 1.25f, 0.75f, 0.5f, 1.0f, 0.95f, true, 1.0f);
    } else if (mType == ZombieType::BOSS) {
        renderer.drawTextWithShadow("ZOMASUR BOSS", center.x, barY - 14.0f, 1.5f, 1.0f, 0.2f, 0.2f, 1.0f, true, 1.5f);
    }

    if (mHealth < mMaxHealth || mType == ZombieType::BOSS || mType == ZombieType::TANK || mType == ZombieType::ELITE) {
        float healthPct = Engine::clamp(mHealth / mMaxHealth, 0.0f, 1.0f);

        // Border & background
        renderer.drawRect(barX - 1.0f, barY - 1.0f, barW + 2.0f, barH + 2.0f, 0.05f, 0.05f, 0.05f, 0.9f);
        renderer.drawRect(barX, barY, barW, barH, 0.25f, 0.08f, 0.08f, 0.85f);
        // Foreground fill
        renderer.drawRect(barX, barY, barW * healthPct, barH, 0.95f, 0.2f, 0.2f, 0.95f);
    }
}

} // namespace Game
