#include "VirtualJoystick.h"
#include <cmath>

namespace UI {

VirtualJoystick::VirtualJoystick(const Engine::Vec2& basePos, float baseRadius, float knobRadius)
    : mBasePos(basePos), mKnobPos(basePos), mBaseRadius(baseRadius),
      mKnobRadius(knobRadius), mActive(false), mTouchId(-1) {
}

void VirtualJoystick::setBasePosition(const Engine::Vec2& basePos) {
    mBasePos = basePos;
    if (!mActive) {
        mKnobPos = basePos;
    }
}

void VirtualJoystick::setTouchZone(const Engine::Rect& zone) {
    mTouchZone = zone;
    mUseCustomZone = true;
}

bool VirtualJoystick::handleTouchDown(int touchId, float x, float y) {
    if (mActive) return false;

    Engine::Vec2 touchPos(x, y);

    bool insideZone = false;
    if (mUseCustomZone) {
        insideZone = mTouchZone.contains(touchPos);
    } else {
        // Default: touch within base radius * 1.5
        insideZone = (touchPos.distanceSquared(mBasePos) <= (mBaseRadius * 1.5f) * (mBaseRadius * 1.5f));
    }

    if (insideZone) {
        mActive = true;
        mTouchId = touchId;
        handleTouchMove(touchId, x, y);
        return true;
    }

    return false;
}

void VirtualJoystick::handleTouchMove(int touchId, float x, float y) {
    if (!mActive || touchId != mTouchId) return;

    Engine::Vec2 touchPos(x, y);
    Engine::Vec2 diff = touchPos - mBasePos;
    float dist = diff.length();

    if (dist > mBaseRadius) {
        mDirection = diff / dist;
        mMagnitude = 1.0f;
        mKnobPos = mBasePos + mDirection * mBaseRadius;
    } else if (dist > 8.0f) {
        mDirection = diff / dist;
        mMagnitude = dist / mBaseRadius;
        mKnobPos = touchPos;
    } else {
        mDirection = Engine::Vec2(0.0f, 0.0f);
        mMagnitude = 0.0f;
        mKnobPos = mBasePos;
    }
}

void VirtualJoystick::handleTouchUp(int touchId) {
    if (mActive && touchId == mTouchId) {
        reset();
    }
}

void VirtualJoystick::reset() {
    mActive = false;
    mTouchId = -1;
    mKnobPos = mBasePos;
    mDirection = Engine::Vec2(0.0f, 0.0f);
    mMagnitude = 0.0f;
}

void VirtualJoystick::render(Engine::Renderer& renderer) {
    // Base circle (outer glow / ring)
    renderer.drawCircle(mBasePos.x, mBasePos.y, mBaseRadius,
                        0.25f, 0.28f, 0.35f, 0.40f, 28);
    // Base inner circle
    renderer.drawCircle(mBasePos.x, mBasePos.y, mBaseRadius * 0.95f,
                        0.15f, 0.18f, 0.22f, 0.45f, 28);

    // Knob circle
    renderer.drawCircle(mKnobPos.x, mKnobPos.y, mKnobRadius,
                        0.75f, 0.80f, 0.90f, mActive ? 0.75f : 0.45f, 20);
    // Knob inner highlight
    renderer.drawCircle(mKnobPos.x, mKnobPos.y, mKnobRadius * 0.6f,
                        0.95f, 0.95f, 1.0f, mActive ? 0.85f : 0.55f, 16);
}

} // namespace UI
