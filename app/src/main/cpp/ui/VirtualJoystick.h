#pragma once

#include "MathUtils.h"
#include "Renderer.h"

namespace UI {

class VirtualJoystick {
public:
    VirtualJoystick(const Engine::Vec2& basePos = Engine::Vec2(150.0f, 500.0f),
                    float baseRadius = 120.0f,
                    float knobRadius = 45.0f);

    void setBasePosition(const Engine::Vec2& basePos);
    void setTouchZone(const Engine::Rect& zone);

    bool handleTouchDown(int touchId, float x, float y);
    void handleTouchMove(int touchId, float x, float y);
    void handleTouchUp(int touchId);
    void reset();

    void render(Engine::Renderer& renderer);

    Engine::Vec2 getDirection() const { return mDirection; }
    float getMagnitude() const { return mMagnitude; }
    bool isActive() const { return mActive; }
    int getTouchId() const { return mTouchId; }

private:
    Engine::Vec2 mBasePos;
    Engine::Vec2 mKnobPos;
    float mBaseRadius = 120.0f;
    float mKnobRadius = 45.0f;

    bool mActive = false;
    int mTouchId = -1;

    Engine::Vec2 mDirection{0.0f, 0.0f};
    float mMagnitude = 0.0f;

    Engine::Rect mTouchZone{0.0f, 0.0f, 0.0f, 0.0f};
    bool mUseCustomZone = false;
};

} // namespace UI
