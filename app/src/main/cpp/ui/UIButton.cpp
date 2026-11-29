#include "UIButton.h"

namespace UI {

UIButton::UIButton(const Engine::Rect& bounds, const std::string& label)
    : mBounds(bounds), mLabel(label) {
}

void UIButton::setColors(float nr, float ng, float nb, float na,
                         float pr, float pg, float pb, float pa) {
    mNormalColor[0] = nr;
    mNormalColor[1] = ng;
    mNormalColor[2] = nb;
    mNormalColor[3] = na;

    mPressedColor[0] = pr;
    mPressedColor[1] = pg;
    mPressedColor[2] = pb;
    mPressedColor[3] = pa;
}

bool UIButton::handleTouchDown(int touchId, float x, float y) {
    if (!mEnabled) return false;

    if (!mIsPressed && mBounds.contains(x, y)) {
        mIsPressed = true;
        mTouchId = touchId;
        mWasJustPressed = true;
        return true;
    }

    return false;
}

bool UIButton::handleTouchUp(int touchId) {
    if (mIsPressed && touchId == mTouchId) {
        mIsPressed = false;
        mTouchId = -1;
        mWasJustReleased = true;
        return true;
    }
    return false;
}

void UIButton::update() {
    mWasJustPressed = false;
    mWasJustReleased = false;
}

void UIButton::reset() {
    mIsPressed = false;
    mWasJustPressed = false;
    mWasJustReleased = false;
    mTouchId = -1;
}

void UIButton::render(Engine::Renderer& renderer) {
    if (!mEnabled) {
        // Disabled color (dark gray)
        renderer.drawRect(mBounds.x, mBounds.y, mBounds.w, mBounds.h,
                          0.2f, 0.2f, 0.2f, 0.5f);
        return;
    }

    const float* c = mIsPressed ? mPressedColor : mNormalColor;

    // Button body
    renderer.drawRect(mBounds.x, mBounds.y, mBounds.w, mBounds.h,
                      c[0], c[1], c[2], c[3]);

    // Border highlight
    renderer.drawRect(mBounds.x, mBounds.y, mBounds.w, 2.0f,
                      c[0] * 1.3f, c[1] * 1.3f, c[2] * 1.3f, c[3]);
    renderer.drawRect(mBounds.x, mBounds.y, 2.0f, mBounds.h,
                      c[0] * 1.3f, c[1] * 1.3f, c[2] * 1.3f, c[3]);

    // Text label
    if (!mLabel.empty()) {
        float scale = 1.8f;
        if (mBounds.h < 40.0f) scale = 1.4f;
        float textH = renderer.getTextHeight(scale);
        float textY = mBounds.y + (mBounds.h - textH) * 0.5f;
        float textX = mBounds.x + mBounds.w * 0.5f;
        renderer.drawTextWithShadow(mLabel, textX, textY, scale, 1.0f, 1.0f, 1.0f, 1.0f, true);
    }
}

} // namespace UI
