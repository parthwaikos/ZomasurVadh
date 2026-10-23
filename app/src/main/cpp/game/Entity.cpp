#include "Entity.h"

namespace Game {

Entity::Entity()
    : mPosition(0.0f, 0.0f), mVelocity(0.0f, 0.0f), mSize(32.0f, 32.0f),
      mHealth(100.0f), mMaxHealth(100.0f), mActive(true) {
}

Entity::Entity(const Engine::Vec2& position, const Engine::Vec2& size, float maxHealth)
    : mPosition(position), mVelocity(0.0f, 0.0f), mSize(size),
      mHealth(maxHealth), mMaxHealth(maxHealth), mActive(true) {
}

void Entity::update(float dt) {
    if (!mActive) return;
    mPosition += mVelocity * dt;
}

void Entity::render(Engine::Renderer& renderer) {
    if (!mActive) return;
    renderer.drawRect(mPosition.x, mPosition.y, mSize.x, mSize.y,
                      mColorR, mColorG, mColorB, mColorA);
}

void Entity::takeDamage(float damage) {
    if (!mActive) return;
    mHealth -= damage;
    if (mHealth <= 0.0f) {
        mHealth = 0.0f;
        mActive = false;
    }
}

bool Entity::isAlive() const {
    return mActive && mHealth > 0.0f;
}

Engine::Rect Entity::getBounds() const {
    return Engine::Rect(mPosition.x, mPosition.y, mSize.x, mSize.y);
}

Engine::Vec2 Entity::getCenter() const {
    return Engine::Vec2(mPosition.x + mSize.x * 0.5f, mPosition.y + mSize.y * 0.5f);
}

void Entity::setCenter(const Engine::Vec2& center) {
    mPosition = Engine::Vec2(center.x - mSize.x * 0.5f, center.y - mSize.y * 0.5f);
}

} // namespace Game
