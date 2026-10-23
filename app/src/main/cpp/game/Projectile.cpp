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
    // Render as small yellow rectangle
    renderer.drawRect(mPosition.x - mSize.x * 0.5f,
                      mPosition.y - mSize.y * 0.5f,
                      mSize.x, mSize.y,
                      1.0f, 0.9f, 0.1f, 1.0f);
}

Engine::Rect Projectile::getBounds() const {
    return Engine::Rect(mPosition.x - mSize.x * 0.5f,
                        mPosition.y - mSize.y * 0.5f,
                        mSize.x, mSize.y);
}

} // namespace Game
