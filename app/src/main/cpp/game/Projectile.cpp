#include "Projectile.h"

namespace Game {

Projectile::Projectile(const Engine::Vec2& position, const Engine::Vec2& direction,
                       float speed, float damage, float maxRange)
    : mPosition(position), mDamage(damage), mMaxRange(maxRange),
      mDistanceTraveled(0.0f), mActive(true) {
    Engine::Vec2 normDir = direction.normalized();
    mVelocity = normDir * speed;
}

void Projectile::update(float dt) {
    if (!mActive) return;

    Engine::Vec2 step = mVelocity * dt;
    mPosition += step;
    mDistanceTraveled += step.length();

    if (mDistanceTraveled >= mMaxRange) {
        mActive = false;
    }
}

void Projectile::render(Engine::Renderer& renderer) {
    if (!mActive) return;

    Engine::Vec2 velNorm = mVelocity.normalized();
    float tailLen = 16.0f;
    Engine::Vec2 tail = mPosition - velNorm * tailLen;

    // Glowing bullet tracer streak
    renderer.drawLine(tail.x, tail.y, mPosition.x, mPosition.y, 1.0f, 0.85f, 0.25f, 0.85f, 2.5f);
    // Incandescent bullet tip
    renderer.drawCircle(mPosition.x, mPosition.y, 3.0f, 1.0f, 1.0f, 0.85f, 1.0f, 8);
}

Engine::Rect Projectile::getBounds() const {
    return Engine::Rect(mPosition.x - mSize.x * 0.5f,
                        mPosition.y - mSize.y * 0.5f,
                        mSize.x, mSize.y);
}

} // namespace Game
