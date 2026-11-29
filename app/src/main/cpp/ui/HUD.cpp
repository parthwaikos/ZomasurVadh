#include "HUD.h"
#include <algorithm>

namespace UI {

void HUD::render(Engine::Renderer& renderer,
                const Game::Player& player,
                int currentWave,
                int totalKills,
                int coins,
                bool objectiveComplete) {
    renderer.beginScreenSpace();

    float screenW = static_cast<float>(renderer.getScreenWidth());
    float screenH = static_cast<float>(renderer.getScreenHeight());

    // 1. Health Bar (top-left)
    float hpBarX = 30.0f;
    float hpBarY = 30.0f;
    float hpBarW = 240.0f;
    float hpBarH = 22.0f;
    float hpPct = Engine::clamp(player.getHealth() / player.getMaxHealth(), 0.0f, 1.0f);

    // HP background & border
    renderer.drawRect(hpBarX - 2.0f, hpBarY - 2.0f, hpBarW + 4.0f, hpBarH + 4.0f, 0.1f, 0.1f, 0.1f, 0.8f);
    renderer.drawRect(hpBarX, hpBarY, hpBarW, hpBarH, 0.25f, 0.08f, 0.08f, 0.85f);
    // HP fill
    renderer.drawRect(hpBarX, hpBarY, hpBarW * hpPct, hpBarH, 0.85f, 0.15f, 0.15f, 0.95f);
    // HP text
    std::string hpStr = "HP " + std::to_string(static_cast<int>(player.getHealth())) + "/" + std::to_string(static_cast<int>(player.getMaxHealth()));
    renderer.drawTextWithShadow(hpStr, hpBarX + 8.0f, hpBarY + 5.0f, 1.7f, 1.0f, 1.0f, 1.0f, 1.0f);

    // 2. Stamina Bar (below health)
    float stBarX = 30.0f;
    float stBarY = hpBarY + hpBarH + 8.0f;
    float stBarW = 180.0f;
    float stBarH = 10.0f;
    float stPct = Engine::clamp(player.getStamina() / player.getMaxStamina(), 0.0f, 1.0f);

    renderer.drawRect(stBarX - 2.0f, stBarY - 2.0f, stBarW + 4.0f, stBarH + 4.0f, 0.1f, 0.1f, 0.1f, 0.8f);
    renderer.drawRect(stBarX, stBarY, stBarW, stBarH, 0.08f, 0.12f, 0.25f, 0.85f);
    renderer.drawRect(stBarX, stBarY, stBarW * stPct, stBarH, 0.20f, 0.60f, 0.95f, 0.95f);
    renderer.drawTextWithShadow("STAMINA", stBarX + 6.0f, stBarY + 1.0f, 1.1f, 1.0f, 1.0f, 1.0f, 0.9f);

    // 3. Ammo Display (bottom-right area)
    const Game::Weapon* weapon = player.getCurrentWeapon();
    if (weapon) {
        float ammoStartX = screenW - 240.0f;
        float ammoStartY = screenH - 65.0f;

        // Weapon name
        renderer.drawTextWithShadow(weapon->getData().name, ammoStartX, ammoStartY - 20.0f, 2.0f, 1.0f, 0.9f, 0.3f, 1.0f);

        if (weapon->isReloading()) {
            // Draw reload progress bar
            float reloadW = 180.0f;
            float reloadH = 20.0f;
            renderer.drawRect(ammoStartX, ammoStartY, reloadW, reloadH, 0.2f, 0.2f, 0.2f, 0.8f);
            renderer.drawRect(ammoStartX, ammoStartY, reloadW * weapon->getReloadProgress(), reloadH, 0.95f, 0.8f, 0.1f, 0.9f);
            renderer.drawTextWithShadow("RELOADING...", ammoStartX + 30.0f, ammoStartY + 3.0f, 1.8f, 1.0f, 0.2f, 0.2f, 1.0f);
        } else {
            int currentAmmo = weapon->getCurrentAmmo();
            int maxDraw = std::min(currentAmmo, 30);
            for (int i = 0; i < maxDraw; ++i) {
                float bulletX = ammoStartX + static_cast<float>(i % 15) * 8.0f;
                float bulletY = ammoStartY + static_cast<float>(i / 15) * 14.0f;
                renderer.drawRect(bulletX, bulletY, 5.0f, 10.0f, 0.95f, 0.85f, 0.15f, 0.9f);
            }

            // Reserve ammo indicator bar & text
            float reservePct = Engine::clamp(static_cast<float>(weapon->getReserveAmmo()) / static_cast<float>(weapon->getData().maxReserve > 0 ? weapon->getData().maxReserve : 1), 0.0f, 1.0f);
            renderer.drawRect(ammoStartX, ammoStartY + 28.0f, 120.0f, 6.0f, 0.2f, 0.2f, 0.2f, 0.7f);
            renderer.drawRect(ammoStartX, ammoStartY + 28.0f, 120.0f * reservePct, 6.0f, 0.7f, 0.7f, 0.7f, 0.9f);
            std::string countStr = std::to_string(weapon->getCurrentAmmo()) + "/" + std::to_string(weapon->getReserveAmmo());
            renderer.drawTextWithShadow(countStr, ammoStartX + 130.0f, ammoStartY + 10.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        }
    }

    // 4. Wave Counter (top-right)
    float waveX = screenW - 200.0f;
    float waveY = 25.0f;
    renderer.drawRect(waveX, waveY, 175.0f, 28.0f, 0.15f, 0.15f, 0.20f, 0.85f);
    renderer.drawTextWithShadow("WAVE " + std::to_string(currentWave), waveX + 12.0f, waveY + 5.0f, 2.2f, 1.0f, 0.85f, 0.2f, 1.0f);

    // 5. Coins Display (top-right, below wave)
    float coinX = screenW - 200.0f;
    float coinY = 58.0f;
    renderer.drawRect(coinX, coinY, 175.0f, 24.0f, 0.15f, 0.15f, 0.20f, 0.85f);
    // Gold icon
    renderer.drawCircle(coinX + 16.0f, coinY + 12.0f, 7.0f, 1.0f, 0.82f, 0.1f, 1.0f, 12);
    renderer.drawTextWithShadow("COINS: " + std::to_string(coins), coinX + 32.0f, coinY + 4.0f, 1.9f, 1.0f, 0.95f, 0.25f, 1.0f);

    // 6. Kill Count Display (below coins)
    float killX = screenW - 200.0f;
    float killY = 87.0f;
    renderer.drawRect(killX, killY, 175.0f, 22.0f, 0.15f, 0.15f, 0.20f, 0.85f);
    renderer.drawTextWithShadow("KILLS: " + std::to_string(totalKills), killX + 12.0f, killY + 3.0f, 1.8f, 0.95f, 0.35f, 0.35f, 1.0f);

    // 7. Mission Objective Indicator (top-center)
    float objW = 320.0f;
    float objX = screenW * 0.5f - objW * 0.5f;
    float objY = 25.0f;
    renderer.drawRect(objX, objY, objW, 26.0f, 0.12f, 0.12f, 0.15f, 0.9f);
    if (objectiveComplete) {
        // Bright green indicator: Escape to exit!
        renderer.drawRect(objX + 2.0f, objY + 2.0f, objW - 4.0f, 22.0f, 0.15f, 0.65f, 0.25f, 0.9f);
        renderer.drawTextWithShadow("EXTRACTION READY - REACH EXIT!", screenW * 0.5f, objY + 5.0f, 1.7f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    } else {
        // Orange/Amber indicator: Clear waves or survive
        renderer.drawRect(objX + 2.0f, objY + 2.0f, objW - 4.0f, 22.0f, 0.70f, 0.40f, 0.1f, 0.9f);
        renderer.drawTextWithShadow("SURVIVE CURRENT WAVE", screenW * 0.5f, objY + 5.0f, 1.7f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    }

    renderer.endScreenSpace();
}

} // namespace UI
