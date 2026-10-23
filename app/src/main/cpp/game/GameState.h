#pragma once

#include <string>

namespace Game {

enum class GameState {
    SPLASH,
    MAIN_MENU,
    CHARACTER_SELECT,
    LEVEL_SELECT,
    PLAYING,
    PAUSED,
    INVENTORY,
    SHOP,
    GAME_OVER,
    MISSION_COMPLETE,
    SETTINGS
};

struct GameStateData {
    GameState currentState = GameState::SPLASH;
    GameState previousState = GameState::SPLASH;
    int currentLevel = 1;
    int currentWave = 1;
    int score = 0;
    int kills = 0;
    int coins = 0;
    float stateTime = 0.0f;
    bool isSurvival = true;
};

} // namespace Game
