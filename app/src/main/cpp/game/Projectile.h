#pragma once

#include "MathUtils.h"
#include "Renderer.h"

namespace Game {

class Projectile {
public:
    Projectile(const Engine::Vec2& position, const Engine::Vec2& direction,
               float speed, float damage, float maxRange);

    void update(float dt);
    void render(Engine::Renderer& renderer);

    bool isActive() const { return mActive; }
    void setActive(bool active) { mActive = active; }

    float getDamage() const { return mDamage; }
    const Engine::Vec2& getPosition() const { return mPosition; }
    Engine::Rect getBounds() const;

private:
    Engine::Vec2 mPosition;
    Engine::Vec2 mVelocity;
    float mDamage;
    float mMaxRange;
    float mDistanceTraveled = 0.0f;
    bool mActive = true;
    Engine::Vec2 mSize{6.0f, 6.0f};
};

} // namespace Game
