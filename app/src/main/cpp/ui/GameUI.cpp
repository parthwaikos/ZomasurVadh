#include "GameUI.h"

namespace UI {

GameUI::GameUI() {
}

void GameUI::init(int screenW, int screenH) {
    mScreenWidth = screenW;
    mScreenHeight = screenH;

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);

    // Movement joystick (bottom-left)
    float joyBaseY = h - 160.0f;
    mMoveJoystick = VirtualJoystick(Engine::Vec2(160.0f, joyBaseY), 105.0f, 42.0f);
    mMoveJoystick.setTouchZone(Engine::Rect(0.0f, h * 0.35f, w * 0.45f, h * 0.65f));

    // Aim joystick (bottom-right)
    mAimJoystick = VirtualJoystick(Engine::Vec2(w - 230.0f, joyBaseY), 100.0f, 40.0f);
    mAimJoystick.setTouchZone(Engine::Rect(w * 0.55f, h * 0.35f, w * 0.45f, h * 0.65f));

    // Sprint button (above movement joystick)
    mSprintButton.setBounds(Engine::Rect(70.0f, joyBaseY - 140.0f, 75.0f, 75.0f));
    mSprintButton.setColors(0.15f, 0.55f, 0.85f, 0.75f, 0.30f, 0.75f, 1.0f, 0.95f);
    mSprintButton.setLabel("SPRINT");

    // Fire button (right side)
    mFireButton.setBounds(Engine::Rect(w - 110.0f, joyBaseY - 50.0f, 85.0f, 85.0f));
    mFireButton.setColors(0.85f, 0.20f, 0.20f, 0.80f, 1.0f, 0.40f, 0.35f, 0.95f);
    mFireButton.setLabel("FIRE");

    // Reload button (above fire button)
    mReloadButton.setBounds(Engine::Rect(w - 110.0f, joyBaseY - 145.0f, 70.0f, 70.0f));
    mReloadButton.setColors(0.85f, 0.70f, 0.10f, 0.75f, 1.0f, 0.85f, 0.25f, 0.95f);
    mReloadButton.setLabel("RELOAD");

    // Switch weapon button (bottom-center)
    mWeaponSwitchButton.setBounds(Engine::Rect(w * 0.5f - 65.0f, h - 65.0f, 130.0f, 50.0f));
    mWeaponSwitchButton.setColors(0.25f, 0.30f, 0.45f, 0.80f, 0.40f, 0.50f, 0.70f, 0.95f);
    mWeaponSwitchButton.setLabel("SWITCH");

    // Pause button (top-right)
    mPauseButton.setBounds(Engine::Rect(w - 65.0f, 20.0f, 45.0f, 45.0f));
    mPauseButton.setColors(0.35f, 0.35f, 0.40f, 0.75f, 0.60f, 0.60f, 0.65f, 0.95f);
    mPauseButton.setLabel("PAUSE");
}

bool GameUI::handleTouchDown(int touchId, float x, float y) {
    if (mPauseButton.handleTouchDown(touchId, x, y)) return true;
    if (mWeaponSwitchButton.handleTouchDown(touchId, x, y)) return true;
    if (mReloadButton.handleTouchDown(touchId, x, y)) return true;
    if (mFireButton.handleTouchDown(touchId, x, y)) return true;
    if (mSprintButton.handleTouchDown(touchId, x, y)) return true;

    if (mMoveJoystick.handleTouchDown(touchId, x, y)) return true;
    if (mAimJoystick.handleTouchDown(touchId, x, y)) return true;

    return false;
}

void GameUI::handleTouchMove(int touchId, float x, float y) {
    mMoveJoystick.handleTouchMove(touchId, x, y);
    mAimJoystick.handleTouchMove(touchId, x, y);
}

void GameUI::handleTouchUp(int touchId) {
    mPauseButton.handleTouchUp(touchId);
    mWeaponSwitchButton.handleTouchUp(touchId);
    mReloadButton.handleTouchUp(touchId);
    mFireButton.handleTouchUp(touchId);
    mSprintButton.handleTouchUp(touchId);

    mMoveJoystick.handleTouchUp(touchId);
    mAimJoystick.handleTouchUp(touchId);
}

void GameUI::update() {
    mFireButton.update();
    mReloadButton.update();
    mSprintButton.update();
    mWeaponSwitchButton.update();
    mPauseButton.update();
}

void GameUI::reset() {
    mMoveJoystick.reset();
    mAimJoystick.reset();
    mFireButton.reset();
    mReloadButton.reset();
    mSprintButton.reset();
    mWeaponSwitchButton.reset();
    mPauseButton.reset();
}

Engine::Vec2 GameUI::getMoveDirection() const {
    return mMoveJoystick.getDirection();
}

Engine::Vec2 GameUI::getAimDirection() const {
    if (mAimJoystick.isActive() && mAimJoystick.getMagnitude() > 0.1f) {
        return mAimJoystick.getDirection();
    }
    return Engine::Vec2(0.0f, 0.0f);
}

bool GameUI::isFirePressed() const {
    return mFireButton.isPressed() || (mAimJoystick.isActive() && mAimJoystick.getMagnitude() > 0.45f);
}

bool GameUI::isReloadPressed() const {
    return mReloadButton.wasJustPressed();
}

bool GameUI::isSprintPressed() const {
    return mSprintButton.isPressed();
}

bool GameUI::isPausePressed() const {
    return mPauseButton.wasJustPressed();
}

bool GameUI::isSwitchWeaponPressed() const {
    return mWeaponSwitchButton.wasJustPressed();
}

void GameUI::render(Engine::Renderer& renderer, const Game::Player& player,
                    int currentWave, int targetWaves, int totalKills, int coins, bool objectiveComplete) {
    renderer.beginScreenSpace();

    // Render Joysticks
    mMoveJoystick.render(renderer);
    mAimJoystick.render(renderer);

    // Render Buttons
    mSprintButton.render(renderer);
    mFireButton.render(renderer);
    mReloadButton.render(renderer);
    mWeaponSwitchButton.render(renderer);
    mPauseButton.render(renderer);

    renderer.endScreenSpace();

    // Render HUD on top
    mHUD.render(renderer, player, currentWave, targetWaves, totalKills, coins, objectiveComplete);
}

} // namespace UI
