#pragma once

#include "MathUtils.h"
#include "Renderer.h"

namespace Game {

class Entity {
public:
    Entity();
    Entity(const Engine::Vec2& position, const Engine::Vec2& size, float maxHealth);
    virtual ~Entity() = default;

    virtual void update(float dt);
    virtual void render(Engine::Renderer& renderer);
    virtual void takeDamage(float damage);
    virtual bool isAlive() const;

    Engine::Rect getBounds() const;
    Engine::Vec2 getCenter() const;
    void setCenter(const Engine::Vec2& center);

    const Engine::Vec2& getPosition() const { return mPosition; }
    void setPosition(const Engine::Vec2& pos) { mPosition = pos; }

    const Engine::Vec2& getVelocity() const { return mVelocity; }
    void setVelocity(const Engine::Vec2& vel) { mVelocity = vel; }

    const Engine::Vec2& getSize() const { return mSize; }
    void setSize(const Engine::Vec2& size) { mSize = size; }

    float getHealth() const { return mHealth; }
    void setHealth(float health) { mHealth = health; }

    float getMaxHealth() const { return mMaxHealth; }
    void setMaxHealth(float maxHealth) { mMaxHealth = maxHealth; }

    bool isActive() const { return mActive; }
    void setActive(bool active) { mActive = active; }

    void setColor(float r, float g, float b, float a = 1.0f) {
        mColorR = r;
        mColorG = g;
        mColorB = b;
        mColorA = a;
    }

protected:
    Engine::Vec2 mPosition{0.0f, 0.0f};
    Engine::Vec2 mVelocity{0.0f, 0.0f};
    Engine::Vec2 mSize{32.0f, 32.0f};

    float mHealth = 100.0f;
    float mMaxHealth = 100.0f;
    bool mActive = true;

    float mColorR = 1.0f;
    float mColorG = 1.0f;
    float mColorB = 1.0f;
    float mColorA = 1.0f;
};

} // namespace Game
