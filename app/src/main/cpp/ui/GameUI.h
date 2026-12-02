#pragma once

#include "VirtualJoystick.h"
#include "UIButton.h"
#include "HUD.h"
#include "Player.h"

namespace UI {

class GameUI {
public:
    GameUI();
    ~GameUI() = default;

    void init(int screenW, int screenH);
    bool handleTouchDown(int touchId, float x, float y);
    void handleTouchMove(int touchId, float x, float y);
    void handleTouchUp(int touchId);
    void update();
    void render(Engine::Renderer& renderer, const Game::Player& player,
                int currentWave, int targetWaves, int totalKills, int coins, bool objectiveComplete);

    Engine::Vec2 getMoveDirection() const;
    Engine::Vec2 getAimDirection() const;

    bool isFirePressed() const;
    bool isReloadPressed() const;
    bool isSprintPressed() const;
    bool isPausePressed() const;
    bool isSwitchWeaponPressed() const;

    void reset();

private:
    int mScreenWidth = 1920;
    int mScreenHeight = 1080;

    VirtualJoystick mMoveJoystick;
    VirtualJoystick mAimJoystick;

    UIButton mFireButton;
    UIButton mReloadButton;
    UIButton mSprintButton;
    UIButton mWeaponSwitchButton;
    UIButton mPauseButton;

    HUD mHUD;
};

} // namespace UI
