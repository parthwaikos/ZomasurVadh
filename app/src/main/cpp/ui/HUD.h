#pragma once

#include "Renderer.h"
#include "Player.h"

namespace UI {

class HUD {
public:
    HUD() = default;
    ~HUD() = default;

    void render(Engine::Renderer& renderer,
                const Game::Player& player,
                int currentWave,
                int targetWaves,
                int totalKills,
                int coins,
                bool objectiveComplete);
};

} // namespace UI
