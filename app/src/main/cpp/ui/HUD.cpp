#include "HUD.h"
#include "TextureManager.h"
#include <algorithm>
#include <cmath>

namespace UI {

void HUD::render(Engine::Renderer& renderer,
                const Game::Player& player,
                int currentWave,
                int targetWaves,
                int totalKills,
                int coins,
                bool objectiveComplete) {
    renderer.beginScreenSpace();

    float screenW = static_cast<float>(renderer.getScreenWidth());
    float screenH = static_cast<float>(renderer.getScreenHeight());
    auto& tm = Engine::TextureManager::getInstance();

    // 1. Survivor Portrait Badge & Health Bar (top-left)
    float portraitX = 40.0f;
    float portraitY = 38.0f;
    float portraitR = 24.0f;

    // Outer tactical badge frame
    renderer.drawCircle(portraitX, portraitY, portraitR + 3.0f, 0.85f, 0.70f, 0.20f, 0.95f, 20);
    renderer.drawCircle(portraitX, portraitY, portraitR, 0.12f, 0.15f, 0.18f, 1.0f, 20);

    // Draw Survivor Head/Shoulders avatar
    Engine::SpriteId avatarSprite = (player.getCharacterType() == 0)
        ? Engine::SpriteId::CHAR_VIKRAM_IDLE
        : Engine::SpriteId::CHAR_PRIYA_IDLE;
    tm.drawSprite(renderer, avatarSprite, portraitX, portraitY, 40.0f, 40.0f, 0.0f);

    float hpBarX = portraitX + portraitR + 12.0f;
    float hpBarY = 24.0f;
    float hpBarW = 220.0f;
    float hpBarH = 18.0f;
    float hpPct = Engine::clamp(player.getHealth() / player.getMaxHealth(), 0.0f, 1.0f);

    // HP background & border
    renderer.drawRect(hpBarX - 2.0f, hpBarY - 2.0f, hpBarW + 4.0f, hpBarH + 4.0f, 0.1f, 0.1f, 0.1f, 0.85f);
    renderer.drawRect(hpBarX, hpBarY, hpBarW, hpBarH, 0.25f, 0.08f, 0.08f, 0.85f);
    renderer.drawRect(hpBarX, hpBarY, hpBarW * hpPct, hpBarH, 0.85f, 0.15f, 0.15f, 0.95f);
    std::string hpStr = "HP " + std::to_string(static_cast<int>(player.getHealth())) + "/" + std::to_string(static_cast<int>(player.getMaxHealth()));
    renderer.drawTextWithShadow(hpStr, hpBarX + 8.0f, hpBarY + 3.0f, 1.6f, 1.0f, 1.0f, 1.0f, 1.0f);

    // 2. Stamina Bar (below health)
    float stBarX = hpBarX;
    float stBarY = hpBarY + hpBarH + 6.0f;
    float stBarW = 160.0f;
    float stBarH = 8.0f;
    float stPct = Engine::clamp(player.getStamina() / player.getMaxStamina(), 0.0f, 1.0f);

    renderer.drawRect(stBarX - 2.0f, stBarY - 2.0f, stBarW + 4.0f, stBarH + 4.0f, 0.1f, 0.1f, 0.1f, 0.85f);
    renderer.drawRect(stBarX, stBarY, stBarW, stBarH, 0.08f, 0.12f, 0.25f, 0.85f);
    renderer.drawRect(stBarX, stBarY, stBarW * stPct, stBarH, 0.20f, 0.60f, 0.95f, 0.95f);

    // 3. Tactical Circular Radar Minimap (top-right, matching Image 6)
    float radarCx = screenW - 65.0f;
    float radarCy = 65.0f;
    float radarRadius = 45.0f;

    // Radar screen base
    renderer.drawCircle(radarCx, radarCy, radarRadius + 2.0f, 0.85f, 0.65f, 0.20f, 0.9f, 24);
    renderer.drawCircle(radarCx, radarCy, radarRadius, 0.06f, 0.10f, 0.08f, 0.95f, 24);
    // Range circles
    renderer.drawCircle(radarCx, radarCy, radarRadius * 0.6f, 0.15f, 0.35f, 0.20f, 0.5f, 18);
    // Crosshairs
    renderer.drawLine(radarCx - radarRadius, radarCy, radarCx + radarRadius, radarCy, 0.15f, 0.40f, 0.20f, 0.5f, 1.0f);
    renderer.drawLine(radarCx, radarCy - radarRadius, radarCx, radarCy + radarRadius, 0.15f, 0.40f, 0.20f, 0.5f, 1.0f);
    // Center Player dot
    renderer.drawCircle(radarCx, radarCy, 4.0f, 0.3f, 0.9f, 0.4f, 1.0f, 10);

    // 4. Wave Counter & Coins (beside radar)
    float statsX = screenW - 225.0f;
    float waveY = 25.0f;
    renderer.drawRect(statsX, waveY, 140.0f, 24.0f, 0.12f, 0.14f, 0.18f, 0.90f);
    std::string waveStr = "WAVE " + std::to_string(currentWave) + "/" + std::to_string(targetWaves);
    renderer.drawTextWithShadow(waveStr, statsX + 10.0f, waveY + 4.0f, 1.8f, 1.0f, 0.85f, 0.2f, 1.0f);

    float coinY = 54.0f;
    renderer.drawRect(statsX, coinY, 140.0f, 22.0f, 0.12f, 0.14f, 0.18f, 0.90f);
    renderer.drawCircle(statsX + 14.0f, coinY + 11.0f, 6.0f, 1.0f, 0.82f, 0.1f, 1.0f, 10);
    renderer.drawTextWithShadow("COINS: " + std::to_string(coins), statsX + 26.0f, coinY + 4.0f, 1.6f, 1.0f, 0.95f, 0.25f, 1.0f);

    float killY = 80.0f;
    renderer.drawRect(statsX, killY, 140.0f, 20.0f, 0.12f, 0.14f, 0.18f, 0.90f);
    renderer.drawTextWithShadow("KILLS: " + std::to_string(totalKills), statsX + 10.0f, killY + 3.0f, 1.5f, 0.95f, 0.35f, 0.35f, 1.0f);

    // 7. Mission Objective Indicator (top-center)
    float objW = 340.0f;
    float objX = screenW * 0.5f - objW * 0.5f;
    float objY = 25.0f;
    renderer.drawRect(objX, objY, objW, 26.0f, 0.12f, 0.12f, 0.15f, 0.9f);
    if (objectiveComplete) {
        renderer.drawRect(objX + 2.0f, objY + 2.0f, objW - 4.0f, 22.0f, 0.15f, 0.65f, 0.25f, 0.9f);
        renderer.drawTextWithShadow("ALL WAVES CLEARED! REGION UNLOCKED!", screenW * 0.5f, objY + 5.0f, 1.55f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    } else if (currentWave >= targetWaves) {
        renderer.drawRect(objX + 2.0f, objY + 2.0f, objW - 4.0f, 22.0f, 0.75f, 0.18f, 0.18f, 0.9f);
        renderer.drawTextWithShadow("FINAL WAVE! CLEAR ZOMBIES TO WIN!", screenW * 0.5f, objY + 5.0f, 1.55f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    } else {
        renderer.drawRect(objX + 2.0f, objY + 2.0f, objW - 4.0f, 22.0f, 0.70f, 0.40f, 0.1f, 0.9f);
        std::string objStr = "CLEAR WAVE " + std::to_string(currentWave) + " OF " + std::to_string(targetWaves);
        renderer.drawTextWithShadow(objStr, screenW * 0.5f, objY + 5.0f, 1.7f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    }

    // 5. Weapon and Ammo Display (bottom-right)
    const Game::Weapon* weapon = player.getCurrentWeapon();
    if (weapon) {
        float ammoStartX = screenW - 240.0f;
        float ammoStartY = screenH - 65.0f;

        // Weapon name banner
        renderer.drawRect(ammoStartX - 10.0f, ammoStartY - 24.0f, 230.0f, 60.0f, 0.10f, 0.12f, 0.15f, 0.85f);
        renderer.drawRect(ammoStartX - 10.0f, ammoStartY - 24.0f, 4.0f, 60.0f, 0.85f, 0.65f, 0.20f, 1.0f);
        renderer.drawTextWithShadow(weapon->getData().name, ammoStartX + 5.0f, ammoStartY - 18.0f, 2.0f, 1.0f, 0.9f, 0.3f, 1.0f);

        if (weapon->isReloading()) {
            float reloadW = 180.0f;
            float reloadH = 16.0f;
            renderer.drawRect(ammoStartX, ammoStartY + 8.0f, reloadW, reloadH, 0.2f, 0.2f, 0.2f, 0.8f);
            renderer.drawRect(ammoStartX, ammoStartY + 8.0f, reloadW * weapon->getReloadProgress(), reloadH, 0.95f, 0.8f, 0.1f, 0.9f);
            renderer.drawTextWithShadow("RELOADING...", ammoStartX + 25.0f, ammoStartY + 9.0f, 1.6f, 1.0f, 0.3f, 0.3f, 1.0f);
        } else {
            std::string countStr = std::to_string(weapon->getCurrentAmmo()) + " / " + std::to_string(weapon->getReserveAmmo());
            renderer.drawTextWithShadow(countStr, ammoStartX + 5.0f, ammoStartY + 6.0f, 2.4f, 1.0f, 1.0f, 1.0f, 1.0f);
        }
    }

    renderer.endScreenSpace();
}

} // namespace UI
