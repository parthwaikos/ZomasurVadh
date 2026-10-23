#pragma once

#include "Renderer.h"
#include "GameState.h"
#include "MathUtils.h"

namespace UI {

enum class MenuAction {
    NONE,
    NEW_GAME,
    CONTINUE,
    SETTINGS,
    EXIT,
    RESUME,
    RESTART,
    MAIN_MENU,
    NEXT_MISSION
};

class MenuScreen {
public:
    MenuScreen();
    ~MenuScreen() = default;

    void setHasSaveData(bool hasSave) { mHasSaveData = hasSave; }
    bool hasSaveData() const { return mHasSaveData; }

    void renderMainMenu(Engine::Renderer& renderer, int screenW, int screenH);
    void renderPauseMenu(Engine::Renderer& renderer, int screenW, int screenH);
    void renderGameOver(Engine::Renderer& renderer, int screenW, int screenH, int kills, int waves, int coins);
    void renderMissionComplete(Engine::Renderer& renderer, int screenW, int screenH, int kills, int waves, int coins);

    MenuAction handleTouch(Game::GameState currentState, float x, float y, int screenW, int screenH);

private:
    bool mHasSaveData = false;
};

} // namespace UI
