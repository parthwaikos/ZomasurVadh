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

    // 2. Stamina Bar (below health)
    float stBarX = 30.0f;
    float stBarY = hpBarY + hpBarH + 8.0f;
    float stBarW = 180.0f;
    float stBarH = 10.0f;
    float stPct = Engine::clamp(player.getStamina() / player.getMaxStamina(), 0.0f, 1.0f);

    renderer.drawRect(stBarX - 2.0f, stBarY - 2.0f, stBarW + 4.0f, stBarH + 4.0f, 0.1f, 0.1f, 0.1f, 0.8f);
    renderer.drawRect(stBarX, stBarY, stBarW, stBarH, 0.08f, 0.12f, 0.25f, 0.85f);
    renderer.drawRect(stBarX, stBarY, stBarW * stPct, stBarH, 0.20f, 0.60f, 0.95f, 0.95f);

    // 3. Ammo Display (bottom-right area)
    const Game::Weapon* weapon = player.getCurrentWeapon();
    if (weapon) {
        float ammoStartX = screenW - 240.0f;
        float ammoStartY = screenH - 65.0f;

        if (weapon->isReloading()) {
            // Draw reload progress bar
            float reloadW = 180.0f;
            float reloadH = 16.0f;
            renderer.drawRect(ammoStartX, ammoStartY, reloadW, reloadH, 0.2f, 0.2f, 0.2f, 0.8f);
            renderer.drawRect(ammoStartX, ammoStartY, reloadW * weapon->getReloadProgress(), reloadH, 0.95f, 0.8f, 0.1f, 0.9f);
        } else {
            int currentAmmo = weapon->getCurrentAmmo();
            int maxDraw = std::min(currentAmmo, 30);
            for (int i = 0; i < maxDraw; ++i) {
                float bulletX = ammoStartX + static_cast<float>(i % 15) * 8.0f;
                float bulletY = ammoStartY + static_cast<float>(i / 15) * 14.0f;
                renderer.drawRect(bulletX, bulletY, 5.0f, 10.0f, 0.95f, 0.85f, 0.15f, 0.9f);
            }

            // Reserve ammo indicator bar
            float reservePct = Engine::clamp(static_cast<float>(weapon->getReserveAmmo()) / static_cast<float>(weapon->getData().maxReserve > 0 ? weapon->getData().maxReserve : 1), 0.0f, 1.0f);
            renderer.drawRect(ammoStartX, ammoStartY + 28.0f, 120.0f, 6.0f, 0.2f, 0.2f, 0.2f, 0.7f);
            renderer.drawRect(ammoStartX, ammoStartY + 28.0f, 120.0f * reservePct, 6.0f, 0.7f, 0.7f, 0.7f, 0.9f);
        }
    }

    // 4. Wave Counter (top-right)
    float waveX = screenW - 190.0f;
    float waveY = 30.0f;
    renderer.drawRect(waveX, waveY, 160.0f, 26.0f, 0.15f, 0.15f, 0.20f, 0.75f);
    // Draw wave notches (1 to currentWave, max 10 shown)
    int shownWaves = std::min(currentWave, 10);
    for (int i = 0; i < shownWaves; ++i) {
        renderer.drawRect(waveX + 10.0f + static_cast<float>(i) * 14.0f, waveY + 6.0f, 8.0f, 14.0f,
                          0.9f, 0.4f, 0.1f, 0.95f);
    }

    // 5. Coins Display (top-right, below wave)
    float coinX = screenW - 190.0f;
    float coinY = 64.0f;
    renderer.drawRect(coinX, coinY, 160.0f, 22.0f, 0.15f, 0.15f, 0.20f, 0.75f);
    // Gold icon
    renderer.drawCircle(coinX + 16.0f, coinY + 11.0f, 7.0f, 1.0f, 0.82f, 0.1f, 1.0f, 12);
    // Coins representation bar
    float coinBarPct = Engine::clamp(static_cast<float>(coins) / 500.0f, 0.05f, 1.0f);
    renderer.drawRect(coinX + 32.0f, coinY + 6.0f, 115.0f * coinBarPct, 10.0f, 0.95f, 0.8f, 0.1f, 0.9f);

    // 6. Kill Count Display (below coins)
    float killX = screenW - 190.0f;
    float killY = 94.0f;
    renderer.drawRect(killX, killY, 160.0f, 18.0f, 0.15f, 0.15f, 0.20f, 0.75f);
    renderer.drawRect(killX + 8.0f, killY + 4.0f, 10.0f, 10.0f, 0.85f, 0.1f, 0.1f, 0.9f);
    float killBarPct = Engine::clamp(static_cast<float>(totalKills) / 50.0f, 0.05f, 1.0f);
    renderer.drawRect(killX + 26.0f, killY + 5.0f, 120.0f * killBarPct, 8.0f, 0.75f, 0.2f, 0.2f, 0.85f);

    // 7. Mission Objective Indicator (top-center)
    float objX = screenW * 0.5f - 90.0f;
    float objY = 25.0f;
    renderer.drawRect(objX, objY, 180.0f, 22.0f, 0.12f, 0.12f, 0.15f, 0.8f);
    if (objectiveComplete) {
        // Bright green indicator: Escape to exit!
        renderer.drawRect(objX + 4.0f, objY + 4.0f, 172.0f, 14.0f, 0.2f, 0.85f, 0.3f, 0.9f);
    } else {
        // Orange/Amber indicator: Clear waves or survive
        renderer.drawRect(objX + 4.0f, objY + 4.0f, 172.0f, 14.0f, 0.85f, 0.55f, 0.1f, 0.9f);
    }

    renderer.endScreenSpace();
}

} // namespace UI
