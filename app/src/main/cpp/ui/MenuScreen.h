#pragma once

#include "Renderer.h"
#include "GameState.h"
#include "MathUtils.h"
#include <vector>

namespace Game {
struct LevelConfig;
class Shop;
}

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
    NEXT_MISSION,
    SELECT_MALE,
    SELECT_FEMALE,
    SELECT_LEVEL_1,
    SELECT_LEVEL_2,
    SELECT_LEVEL_3,
    SELECT_LEVEL_4,
    OPEN_SHOP,
    BACK,
    BUY_WEAPON_SHOTGUN,
    BUY_WEAPON_RIFLE,
    BUY_WEAPON_SNIPER,
    BUY_WEAPON_LMG,
    BUY_ITEM_HEALTH,
    BUY_ITEM_AMMO,
    TOGGLE_SOUND
};

class MenuScreen {
public:
    MenuScreen();
    ~MenuScreen() = default;

    void setHasSaveData(bool hasSave) { mHasSaveData = hasSave; }
    bool hasSaveData() const { return mHasSaveData; }

    int getSelectedCharacter() const { return mSelectedCharacter; }
    void setSelectedCharacter(int ch) { mSelectedCharacter = ch; }

    void renderMainMenu(Engine::Renderer& renderer, int screenW, int screenH);
    void renderPauseMenu(Engine::Renderer& renderer, int screenW, int screenH);
    void renderGameOver(Engine::Renderer& renderer, int screenW, int screenH, int kills, int waves, int coins);
    void renderMissionComplete(Engine::Renderer& renderer, int screenW, int screenH, int kills, int waves, int coins);
    void renderCharacterSelect(Engine::Renderer& renderer, int screenW, int screenH);
    void renderLevelSelect(Engine::Renderer& renderer, int screenW, int screenH, int unlockedLevels);
    void renderShop(Engine::Renderer& renderer, int screenW, int screenH, int playerCoins, const Game::Shop& shop);
    void renderSettings(Engine::Renderer& renderer, int screenW, int screenH, float masterVolume);

    MenuAction handleTouch(Game::GameState currentState, float x, float y, int screenW, int screenH);

private:
    bool mHasSaveData = false;
    int mSelectedCharacter = 0;
    int mUnlockedLevels = 1;
};

} // namespace UI
