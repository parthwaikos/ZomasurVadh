#pragma once

#include "MathUtils.h"
#include "Renderer.h"
#include <string>

namespace UI {

class UIButton {
public:
    UIButton(const Engine::Rect& bounds = Engine::Rect(), const std::string& label = "");

    void setBounds(const Engine::Rect& bounds) { mBounds = bounds; }
    const Engine::Rect& getBounds() const { return mBounds; }

    void setColors(float nr, float ng, float nb, float na,
                   float pr, float pg, float pb, float pa);

    bool handleTouchDown(int touchId, float x, float y);
    bool handleTouchUp(int touchId);
    void update();
    void render(Engine::Renderer& renderer);
    void reset();

    bool isPressed() const { return mIsPressed; }
    bool wasJustPressed() const { return mWasJustPressed; }
    bool wasJustReleased() const { return mWasJustReleased; }

    void setEnabled(bool enabled) { mEnabled = enabled; }
    bool isEnabled() const { return mEnabled; }

    const std::string& getLabel() const { return mLabel; }
    void setLabel(const std::string& label) { mLabel = label; }

private:
    Engine::Rect mBounds;
    std::string mLabel;

    float mNormalColor[4] = {0.25f, 0.35f, 0.50f, 0.85f};
    float mPressedColor[4] = {0.45f, 0.65f, 0.90f, 0.95f};

    bool mIsPressed = false;
    bool mWasJustPressed = false;
    bool mWasJustReleased = false;
    bool mEnabled = true;
    int mTouchId = -1;
};

} // namespace UI
