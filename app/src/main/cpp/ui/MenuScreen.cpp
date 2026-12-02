#include "MenuScreen.h"
#include "AudioManager.h"
#include "Shop.h"
#include "TextureManager.h"
#include <algorithm>

namespace UI {

MenuScreen::MenuScreen() : mHasSaveData(false), mSelectedCharacter(0), mUnlockedLevels(1) {
}

void MenuScreen::renderMainMenu(Engine::Renderer& renderer, int screenW, int screenH) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Background gradient overlay
    renderer.drawRect(0.0f, 0.0f, w, h, 0.06f, 0.07f, 0.09f, 1.0f);

    // Title Box (large red header placeholder with dark gold border)
    float titleW = 520.0f;
    float titleH = 85.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.12f;

    // Title outer border & fill
    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.85f, 0.65f, 0.15f, 0.9f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.70f, 0.10f, 0.12f, 1.0f);
    // Title inner decorative stripe
    renderer.drawRect(titleX + 15.0f, titleY + titleH - 12.0f, titleW - 30.0f, 4.0f, 0.95f, 0.85f, 0.3f, 0.9f);

    // Title Text
    renderer.drawTextWithShadow("ZOMASUR VADH", cx, titleY + 16.0f, 4.0f, 1.0f, 0.90f, 0.25f, 1.0f, true);
    renderer.drawTextWithShadow("THE DEAD RISE. INDIA FIGHTS BACK.", cx, titleY + 54.0f, 1.8f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Buttons
    float btnW = 340.0f;
    float btnH = 55.0f;
    float btnX = cx - btnW * 0.5f;
    float startY = h * 0.35f;
    float spacing = 75.0f;

    // 1. "New Game"
    renderer.drawRect(btnX, startY, btnW, btnH, 0.18f, 0.55f, 0.25f, 0.9f);
    renderer.drawRect(btnX, startY, btnW, 3.0f, 0.30f, 0.80f, 0.40f, 1.0f);
    renderer.drawTextWithShadow("NEW GAME", cx, startY + 18.0f, 2.6f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // 2. "Continue"
    float contAlpha = mHasSaveData ? 0.9f : 0.35f;
    renderer.drawRect(btnX, startY + spacing, btnW, btnH, 0.20f, 0.40f, 0.70f, contAlpha);
    if (mHasSaveData) {
        renderer.drawRect(btnX, startY + spacing, btnW, 3.0f, 0.35f, 0.60f, 0.95f, 1.0f);
    }
    renderer.drawTextWithShadow("CONTINUE", cx, startY + spacing + 18.0f, 2.6f, 1.0f, 1.0f, 1.0f, contAlpha, true);

    // 3. "Settings"
    renderer.drawRect(btnX, startY + spacing * 2.0f, btnW, btnH, 0.35f, 0.38f, 0.45f, 0.9f);
    renderer.drawRect(btnX, startY + spacing * 2.0f, btnW, 3.0f, 0.55f, 0.58f, 0.65f, 1.0f);
    renderer.drawTextWithShadow("SETTINGS", cx, startY + spacing * 2.0f + 18.0f, 2.6f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // 4. "Exit"
    renderer.drawRect(btnX, startY + spacing * 3.0f, btnW, btnH, 0.65f, 0.20f, 0.20f, 0.9f);
    renderer.drawRect(btnX, startY + spacing * 3.0f, btnW, 3.0f, 0.85f, 0.35f, 0.35f, 1.0f);
    renderer.drawTextWithShadow("EXIT", cx, startY + spacing * 3.0f + 18.0f, 2.6f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

void MenuScreen::renderPauseMenu(Engine::Renderer& renderer, int screenW, int screenH) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Semi-transparent dark overlay
    renderer.drawRect(0.0f, 0.0f, w, h, 0.0f, 0.0f, 0.0f, 0.75f);

    // Pause Dialog Box
    float dialogW = 420.0f;
    float dialogH = 340.0f;
    float dialogX = cx - dialogW * 0.5f;
    float dialogY = h * 0.22f;

    renderer.drawRect(dialogX - 2.0f, dialogY - 2.0f, dialogW + 4.0f, dialogH + 4.0f, 0.4f, 0.4f, 0.45f, 0.9f);
    renderer.drawRect(dialogX, dialogY, dialogW, dialogH, 0.12f, 0.13f, 0.16f, 0.95f);

    // Pause Title
    renderer.drawRect(dialogX + 30.0f, dialogY + 20.0f, dialogW - 60.0f, 40.0f, 0.30f, 0.35f, 0.45f, 0.9f);
    renderer.drawTextWithShadow("GAME PAUSED", cx, dialogY + 28.0f, 2.6f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Buttons
    float btnW = 320.0f;
    float btnH = 50.0f;
    float btnX = cx - btnW * 0.5f;
    float startY = dialogY + 80.0f;
    float spacing = 68.0f;

    // Resume
    renderer.drawRect(btnX, startY, btnW, btnH, 0.20f, 0.60f, 0.30f, 0.9f);
    renderer.drawTextWithShadow("RESUME", cx, startY + 16.0f, 2.4f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Restart
    renderer.drawRect(btnX, startY + spacing, btnW, btnH, 0.75f, 0.50f, 0.15f, 0.9f);
    renderer.drawTextWithShadow("RESTART MISSION", cx, startY + spacing + 16.0f, 2.2f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Main Menu
    renderer.drawRect(btnX, startY + spacing * 2.0f, btnW, btnH, 0.55f, 0.20f, 0.20f, 0.9f);
    renderer.drawTextWithShadow("MAIN MENU", cx, startY + spacing * 2.0f + 16.0f, 2.4f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

void MenuScreen::renderGameOver(Engine::Renderer& renderer, int screenW, int screenH, int kills, int waves, int coins) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Dark reddish overlay
    renderer.drawRect(0.0f, 0.0f, w, h, 0.10f, 0.02f, 0.02f, 0.85f);

    // "GAME OVER" indicator (large red rect)
    float titleW = 460.0f;
    float titleH = 75.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.15f;

    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.95f, 0.1f, 0.1f, 0.95f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.65f, 0.08f, 0.08f, 1.0f);
    renderer.drawTextWithShadow("YOU HAVE DIED", cx, titleY + 22.0f, 3.6f, 1.0f, 0.9f, 0.9f, 1.0f, true);

    // Stats display
    float statsW = 380.0f;
    float statsH = 130.0f;
    float statsX = cx - statsW * 0.5f;
    float statsY = h * 0.33f;

    renderer.drawRect(statsX, statsY, statsW, statsH, 0.12f, 0.12f, 0.14f, 0.95f);

    // Kills bar (red)
    float killPct = Engine::clamp(static_cast<float>(kills) / 40.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 20.0f, (statsW - 40.0f) * killPct, 18.0f, 0.85f, 0.2f, 0.2f, 0.9f);
    renderer.drawTextWithShadow("ZOMBIES KILLED: " + std::to_string(kills), statsX + 25.0f, statsY + 22.0f, 1.8f, 1.0f, 1.0f, 1.0f, 1.0f);

    // Waves bar (orange)
    float wavePct = Engine::clamp(static_cast<float>(waves) / 10.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 54.0f, (statsW - 40.0f) * wavePct, 18.0f, 0.90f, 0.5f, 0.1f, 0.9f);
    renderer.drawTextWithShadow("WAVES SURVIVED: " + std::to_string(waves), statsX + 25.0f, statsY + 56.0f, 1.8f, 1.0f, 1.0f, 1.0f, 1.0f);

    // Coins bar (gold)
    float coinPct = Engine::clamp(static_cast<float>(coins) / 300.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 88.0f, (statsW - 40.0f) * coinPct, 18.0f, 0.95f, 0.8f, 0.1f, 0.9f);
    renderer.drawTextWithShadow("COINS COLLECTED: " + std::to_string(coins), statsX + 25.0f, statsY + 90.0f, 1.8f, 1.0f, 0.9f, 0.2f, 1.0f);

    // Buttons
    float btnW = 320.0f;
    float btnH = 55.0f;
    float btnX = cx - btnW * 0.5f;

    // Retry button
    renderer.drawRect(btnX, h * 0.60f, btnW, btnH, 0.20f, 0.60f, 0.30f, 0.9f);
    renderer.drawTextWithShadow("RETRY", cx, h * 0.60f + 18.0f, 2.5f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    // Main Menu button
    renderer.drawRect(btnX, h * 0.72f, btnW, btnH, 0.35f, 0.35f, 0.40f, 0.9f);
    renderer.drawTextWithShadow("MAIN MENU", cx, h * 0.72f + 18.0f, 2.5f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

void MenuScreen::renderMissionComplete(Engine::Renderer& renderer, int screenW, int screenH, int kills, int waves, int coins) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Dark greenish overlay
    renderer.drawRect(0.0f, 0.0f, w, h, 0.02f, 0.08f, 0.04f, 0.85f);

    // Success indicator (large green rect)
    float titleW = 500.0f;
    float titleH = 75.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.15f;

    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.3f, 0.95f, 0.4f, 0.95f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.12f, 0.65f, 0.25f, 1.0f);
    renderer.drawTextWithShadow("MISSION ACCOMPLISHED!", cx, titleY + 24.0f, 3.2f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Stats display
    float statsW = 380.0f;
    float statsH = 130.0f;
    float statsX = cx - statsW * 0.5f;
    float statsY = h * 0.33f;

    renderer.drawRect(statsX, statsY, statsW, statsH, 0.12f, 0.14f, 0.12f, 0.95f);

    // Kills bar (red)
    float killPct = Engine::clamp(static_cast<float>(kills) / 40.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 20.0f, (statsW - 40.0f) * killPct, 18.0f, 0.85f, 0.2f, 0.2f, 0.9f);
    renderer.drawTextWithShadow("ZOMBIES PURGED: " + std::to_string(kills), statsX + 25.0f, statsY + 22.0f, 1.8f, 1.0f, 1.0f, 1.0f, 1.0f);

    // Waves bar (orange)
    float wavePct = Engine::clamp(static_cast<float>(waves) / 10.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 54.0f, (statsW - 40.0f) * wavePct, 18.0f, 0.90f, 0.5f, 0.1f, 0.9f);
    renderer.drawTextWithShadow("WAVES CLEARED: " + std::to_string(waves), statsX + 25.0f, statsY + 56.0f, 1.8f, 1.0f, 1.0f, 1.0f, 1.0f);

    // Coins bar (gold)
    float coinPct = Engine::clamp(static_cast<float>(coins) / 300.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 88.0f, (statsW - 40.0f) * coinPct, 18.0f, 0.95f, 0.8f, 0.1f, 0.9f);
    renderer.drawTextWithShadow("MISSION REWARD: +" + std::to_string(coins) + " COINS", statsX + 25.0f, statsY + 90.0f, 1.8f, 1.0f, 0.9f, 0.2f, 1.0f);

    // Buttons
    float btnW = 320.0f;
    float btnH = 55.0f;
    float btnX = cx - btnW * 0.5f;

    // Next Mission button
    renderer.drawRect(btnX, h * 0.60f, btnW, btnH, 0.18f, 0.55f, 0.85f, 0.9f);
    renderer.drawTextWithShadow("NEXT MISSION", cx, h * 0.60f + 18.0f, 2.5f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    // Main Menu button
    renderer.drawRect(btnX, h * 0.72f, btnW, btnH, 0.35f, 0.35f, 0.40f, 0.9f);
    renderer.drawTextWithShadow("MAIN MENU", cx, h * 0.72f + 18.0f, 2.5f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

void MenuScreen::renderCharacterSelect(Engine::Renderer& renderer, int screenW, int screenH) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Dark background
    renderer.drawRect(0.0f, 0.0f, w, h, 0.06f, 0.07f, 0.09f, 1.0f);

    // Title bar at top
    float titleW = 480.0f;
    float titleH = 75.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.12f;

    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.85f, 0.65f, 0.15f, 0.9f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.18f, 0.35f, 0.55f, 1.0f);
    renderer.drawRect(titleX + 15.0f, titleY + titleH - 10.0f, titleW - 30.0f, 4.0f, 0.95f, 0.85f, 0.3f, 0.9f);
    renderer.drawTextWithShadow("SELECT SURVIVOR", cx, titleY + 24.0f, 3.2f, 1.0f, 0.9f, 0.3f, 1.0f, true);

    // Two side-by-side rectangles (character cards):
    float cardW = 180.0f;
    float cardH = 220.0f;

    // Left (male): Vikram
    float maleX = w * 0.28f - cardW * 0.5f;
    float maleY = h * 0.38f;

    float maleAlpha = (mSelectedCharacter == 0) ? 1.0f : 0.4f;
    renderer.drawRect(maleX - 3.0f, maleY - 3.0f, cardW + 6.0f, cardH + 6.0f, 0.2f, 0.9f, 0.35f, maleAlpha);
    renderer.drawRect(maleX, maleY, cardW, cardH, 0.12f, 0.28f, 0.16f, 0.95f);
    
    // Character Avatar
    renderer.drawCircle(maleX + cardW * 0.5f, maleY + 55.0f, 38.0f, 0.15f, 0.35f, 0.20f, 1.0f, 20);
    Engine::TextureManager::getInstance().drawSprite(renderer, Engine::SpriteId::CHAR_VIKRAM_IDLE,
                                                     maleX + cardW * 0.5f, maleY + 55.0f, 65.0f, 65.0f, 0.0f);

    renderer.drawTextWithShadow("VIKRAM", maleX + cardW * 0.5f, maleY + 110.0f, 2.4f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    renderer.drawTextWithShadow("SOLDIER", maleX + cardW * 0.5f, maleY + 135.0f, 1.8f, 0.7f, 0.9f, 0.7f, 1.0f, true);
    renderer.drawTextWithShadow("+20% HP", maleX + cardW * 0.5f, maleY + 158.0f, 1.8f, 0.3f, 1.0f, 0.4f, 1.0f, true);
    
    float mBadgeY = maleY + cardH - 32.0f;
    renderer.drawRect(maleX + 15.0f, mBadgeY, cardW - 30.0f, 24.0f, 0.18f, 0.55f, 0.25f, 0.9f);
    renderer.drawTextWithShadow((mSelectedCharacter == 0) ? "[ACTIVE]" : "SELECT", maleX + cardW * 0.5f, mBadgeY + 6.0f, 1.7f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Right (female): Priya
    float femaleX = w * 0.72f - cardW * 0.5f;
    float femaleY = h * 0.38f;

    float femaleAlpha = (mSelectedCharacter == 1) ? 1.0f : 0.4f;
    renderer.drawRect(femaleX - 3.0f, femaleY - 3.0f, cardW + 6.0f, cardH + 6.0f, 0.3f, 0.65f, 0.95f, femaleAlpha);
    renderer.drawRect(femaleX, femaleY, cardW, cardH, 0.12f, 0.20f, 0.35f, 0.95f);

    // Character Avatar
    renderer.drawCircle(femaleX + cardW * 0.5f, femaleY + 55.0f, 38.0f, 0.15f, 0.22f, 0.38f, 1.0f, 20);
    Engine::TextureManager::getInstance().drawSprite(renderer, Engine::SpriteId::CHAR_PRIYA_IDLE,
                                                     femaleX + cardW * 0.5f, femaleY + 55.0f, 65.0f, 65.0f, 0.0f);

    renderer.drawTextWithShadow("PRIYA", femaleX + cardW * 0.5f, femaleY + 110.0f, 2.4f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    renderer.drawTextWithShadow("SPEC-OPS", femaleX + cardW * 0.5f, femaleY + 135.0f, 1.8f, 0.6f, 0.85f, 1.0f, 1.0f, true);
    renderer.drawTextWithShadow("+15% SPEED", femaleX + cardW * 0.5f, femaleY + 158.0f, 1.8f, 0.4f, 0.8f, 1.0f, 1.0f, true);

    float fBadgeY = femaleY + cardH - 32.0f;
    renderer.drawRect(femaleX + 15.0f, fBadgeY, cardW - 30.0f, 24.0f, 0.20f, 0.45f, 0.75f, 0.9f);
    renderer.drawTextWithShadow((mSelectedCharacter == 1) ? "[ACTIVE]" : "SELECT", femaleX + cardW * 0.5f, fBadgeY + 6.0f, 1.7f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Back button
    float backW = 200.0f;
    float backH = 45.0f;
    float backX = cx - backW * 0.5f;
    float backY = h * 0.85f;
    renderer.drawRect(backX, backY, backW, backH, 0.45f, 0.2f, 0.2f, 0.9f);
    renderer.drawRect(backX, backY, backW, 3.0f, 0.7f, 0.3f, 0.3f, 1.0f);
    renderer.drawTextWithShadow("BACK", cx, backY + 14.0f, 2.3f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

void MenuScreen::renderLevelSelect(Engine::Renderer& renderer, int screenW, int screenH, int unlockedLevels) {
    mUnlockedLevels = unlockedLevels;
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Dark background
    renderer.drawRect(0.0f, 0.0f, w, h, 0.06f, 0.07f, 0.09f, 1.0f);

    // Title bar at top
    float titleW = 460.0f;
    float titleH = 65.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.08f;

    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.85f, 0.65f, 0.15f, 0.9f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.55f, 0.15f, 0.18f, 1.0f);
    renderer.drawRect(titleX + 15.0f, titleY + titleH - 10.0f, titleW - 30.0f, 4.0f, 0.95f, 0.85f, 0.3f, 0.9f);
    renderer.drawTextWithShadow("SELECT CAMPAIGN REGION", cx, titleY + 20.0f, 2.8f, 1.0f, 0.9f, 0.3f, 1.0f, true);

    // 4 level buttons stacked vertically, each 460x55, centered:
    float btnW = 460.0f;
    float btnH = 55.0f;
    float btnX = cx - btnW * 0.5f;
    float startY = h * 0.22f;
    float spacing = 70.0f;

    struct LevelInfo {
        float r, g, b;
        const char* name;
        const char* threat;
    };
    LevelInfo levels[4] = {
        {0.20f, 0.80f, 0.30f, "1. PUNE - FALLEN CITY", "THREAT: LOW"},
        {0.90f, 0.85f, 0.20f, "2. MUMBAI - QUARANTINE ZONE", "THREAT: MED"},
        {0.95f, 0.50f, 0.15f, "3. MUNNAR - SECRET LAB", "THREAT: HIGH"},
        {0.90f, 0.20f, 0.20f, "4. MANALI - LAST STAND", "THREAT: EXTREME"}
    };

    for (int i = 0; i < 4; ++i) {
        float y = startY + static_cast<float>(i) * spacing;
        bool isUnlocked = (i + 1 <= unlockedLevels);

        // Button background
        renderer.drawRect(btnX, y, btnW, btnH, 0.15f, 0.18f, 0.22f, 0.95f);

        // Difficulty indicator bar on left
        renderer.drawRect(btnX, y, 16.0f, btnH, levels[i].r, levels[i].g, levels[i].b, 1.0f);

        // Name and threat text
        renderer.drawTextWithShadow(levels[i].name, btnX + 30.0f, y + 12.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, false);
        
        if (isUnlocked) {
            renderer.drawTextWithShadow(levels[i].threat, btnX + 30.0f, y + 33.0f, 1.5f, levels[i].r, levels[i].g, levels[i].b, 1.0f, false);
            renderer.drawTextWithShadow("[START]", btnX + btnW - 35.0f, y + 20.0f, 2.0f, 0.3f, 0.9f, 0.4f, 1.0f, true);
        } else {
            // Locked levels: gray overlay
            renderer.drawRect(btnX, y, btnW, btnH, 0.04f, 0.04f, 0.05f, 0.70f);
            renderer.drawTextWithShadow("[LOCKED]", btnX + btnW - 45.0f, y + 20.0f, 1.8f, 0.7f, 0.7f, 0.7f, 1.0f, true);
        }
    }

    // Back and Shop buttons
    float btnBW = 160.0f;
    float btnBH = 45.0f;
    float backX = cx - 180.0f;
    float shopX = cx + 20.0f;
    float bottomY = startY + 4.0f * spacing + 15.0f;
    if (bottomY + btnBH > h - 15.0f) bottomY = h - 60.0f;

    // Back button
    renderer.drawRect(backX, bottomY, btnBW, btnBH, 0.45f, 0.2f, 0.2f, 0.9f);
    renderer.drawRect(backX, bottomY, btnBW, 3.0f, 0.7f, 0.3f, 0.3f, 1.0f);
    renderer.drawTextWithShadow("BACK", backX + btnBW * 0.5f, bottomY + 14.0f, 2.2f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Shop button
    renderer.drawRect(shopX, bottomY, btnBW, btnBH, 0.85f, 0.65f, 0.15f, 0.9f);
    renderer.drawRect(shopX, bottomY, btnBW, 3.0f, 0.95f, 0.85f, 0.35f, 1.0f);
    renderer.drawTextWithShadow("ARMORY SHOP", shopX + btnBW * 0.5f, bottomY + 14.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

void MenuScreen::renderShop(Engine::Renderer& renderer, int screenW, int screenH, int playerCoins, const Game::Shop& shop) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Background
    renderer.drawRect(0.0f, 0.0f, w, h, 0.06f, 0.07f, 0.09f, 1.0f);

    // Title Bar
    float titleW = 460.0f;
    float titleH = 65.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.05f;

    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.85f, 0.65f, 0.15f, 0.9f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.75f, 0.50f, 0.10f, 1.0f);
    renderer.drawRect(titleX + 15.0f, titleY + titleH - 10.0f, titleW - 30.0f, 4.0f, 0.95f, 0.85f, 0.3f, 0.9f);
    renderer.drawTextWithShadow("ARMORY & REQUISITIONS", cx, titleY + 20.0f, 2.8f, 1.0f, 0.95f, 0.3f, 1.0f, true);

    // Player Coins Bar at top right
    float coinBarW = 180.0f;
    float coinBarH = 38.0f;
    float coinBarX = w - coinBarW - 25.0f;
    float coinBarY = h * 0.06f;
    renderer.drawRect(coinBarX, coinBarY, coinBarW, coinBarH, 0.15f, 0.18f, 0.22f, 0.95f);
    renderer.drawRect(coinBarX, coinBarY, 8.0f, coinBarH, 0.95f, 0.8f, 0.1f, 1.0f);
    char coinStr[32];
    snprintf(coinStr, sizeof(coinStr), "COINS: %d", playerCoins);
    renderer.drawTextWithShadow(coinStr, coinBarX + coinBarW * 0.5f, coinBarY + 11.0f, 2.0f, 1.0f, 0.85f, 0.2f, 1.0f, true);

    // 4 Weapon Purchase Cards in 2 columns:
    float cardW = 320.0f;
    float cardH = 95.0f;
    float leftColX = cx - cardW - 15.0f;
    float rightColX = cx + 15.0f;
    float row1Y = h * 0.18f;
    float row2Y = h * 0.36f;

    struct WeaponCardLayout {
        float x, y;
        Game::WeaponType type;
        const char* name;
        int price;
    };

    WeaponCardLayout wCards[4] = {
        {leftColX, row1Y, Game::WeaponType::SHOTGUN, "SHOTGUN", 400},
        {rightColX, row1Y, Game::WeaponType::ASSAULT_RIFLE, "ASSAULT RIFLE", 500},
        {leftColX, row2Y, Game::WeaponType::SNIPER, "SNIPER RIFLE", 750},
        {rightColX, row2Y, Game::WeaponType::LMG, "HEAVY LMG", 1000}
    };

    for (const auto& card : wCards) {
        bool unlocked = shop.isWeaponUnlocked(card.type);
        bool canBuy = !unlocked && (playerCoins >= card.price);

        renderer.drawRect(card.x, card.y, cardW, cardH, 0.14f, 0.16f, 0.20f, 0.95f);

        if (unlocked) {
            renderer.drawRect(card.x, card.y, 10.0f, cardH, 0.2f, 0.85f, 0.3f, 1.0f);
        } else if (canBuy) {
            renderer.drawRect(card.x, card.y, 10.0f, cardH, 0.95f, 0.75f, 0.15f, 1.0f);
        } else {
            renderer.drawRect(card.x, card.y, 10.0f, cardH, 0.5f, 0.2f, 0.2f, 1.0f);
        }

        // Weapon name & price text
        renderer.drawTextWithShadow(card.name, card.x + 25.0f, card.y + 20.0f, 2.2f, 1.0f, 1.0f, 1.0f, 1.0f, false);
        char priceStr[32];
        snprintf(priceStr, sizeof(priceStr), "PRICE: %d C", card.price);
        renderer.drawTextWithShadow(priceStr, card.x + 25.0f, card.y + 52.0f, 1.8f, 0.95f, 0.80f, 0.25f, 1.0f, false);

        float badgeW = 95.0f;
        float badgeH = 34.0f;
        float badgeX = card.x + cardW - badgeW - 15.0f;
        float badgeY = card.y + (cardH - badgeH) * 0.5f;

        if (unlocked) {
            renderer.drawRect(badgeX, badgeY, badgeW, badgeH, 0.15f, 0.45f, 0.20f, 0.9f);
            renderer.drawTextWithShadow("OWNED", badgeX + badgeW * 0.5f, badgeY + 9.0f, 1.8f, 0.4f, 1.0f, 0.5f, 1.0f, true);
        } else if (canBuy) {
            renderer.drawRect(badgeX, badgeY, badgeW, badgeH, 0.85f, 0.65f, 0.15f, 0.9f);
            renderer.drawRect(badgeX, badgeY, badgeW, 2.0f, 1.0f, 0.9f, 0.3f, 1.0f);
            renderer.drawTextWithShadow("BUY", badgeX + badgeW * 0.5f, badgeY + 9.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, true);
        } else {
            renderer.drawRect(badgeX, badgeY, badgeW, badgeH, 0.30f, 0.20f, 0.20f, 0.7f);
            renderer.drawTextWithShadow("LOCKED", badgeX + badgeW * 0.5f, badgeY + 9.0f, 1.8f, 0.7f, 0.7f, 0.7f, 1.0f, true);
        }
    }

    // Item consumables
    float itemRowY = h * 0.56f;
    float itemCardH = 80.0f;

    // Health Pack
    renderer.drawRect(leftColX, itemRowY, cardW, itemCardH, 0.14f, 0.16f, 0.20f, 0.95f);
    renderer.drawRect(leftColX, itemRowY, 10.0f, itemCardH, 0.85f, 0.2f, 0.2f, 1.0f);
    Engine::TextureManager::getInstance().drawSprite(renderer, Engine::SpriteId::ICON_MEDKIT, leftColX + 38.0f, itemRowY + 40.0f, 36.0f, 36.0f);
    renderer.drawTextWithShadow("MEDIKIT (+50 HP)", leftColX + 68.0f, itemRowY + 18.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, false);
    renderer.drawTextWithShadow("COST: 50 COINS", leftColX + 68.0f, itemRowY + 45.0f, 1.7f, 0.95f, 0.8f, 0.25f, 1.0f, false);
    
    float hBadgeX = leftColX + cardW - 105.0f;
    float hBadgeY = itemRowY + (itemCardH - 34.0f) * 0.5f;
    float hAlpha = (playerCoins >= 50) ? 0.9f : 0.4f;
    renderer.drawRect(hBadgeX, hBadgeY, 90.0f, 34.0f, 0.2f, 0.65f, 0.25f, hAlpha);
    renderer.drawTextWithShadow("BUY", hBadgeX + 45.0f, hBadgeY + 9.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Ammo Pack
    renderer.drawRect(rightColX, itemRowY, cardW, itemCardH, 0.14f, 0.16f, 0.20f, 0.95f);
    renderer.drawRect(rightColX, itemRowY, 10.0f, itemCardH, 0.2f, 0.5f, 0.9f, 1.0f);
    Engine::TextureManager::getInstance().drawSprite(renderer, Engine::SpriteId::ICON_AMMO_CRATE, rightColX + 38.0f, itemRowY + 40.0f, 36.0f, 36.0f);
    renderer.drawTextWithShadow("AMMO CRATE (+60 RDS)", rightColX + 68.0f, itemRowY + 18.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, false);
    renderer.drawTextWithShadow("COST: 30 COINS", rightColX + 68.0f, itemRowY + 45.0f, 1.7f, 0.95f, 0.8f, 0.25f, 1.0f, false);
    
    float aBadgeX = rightColX + cardW - 105.0f;
    float aBadgeY = itemRowY + (itemCardH - 34.0f) * 0.5f;
    float aAlpha = (playerCoins >= 30) ? 0.9f : 0.4f;
    renderer.drawRect(aBadgeX, aBadgeY, 90.0f, 34.0f, 0.2f, 0.65f, 0.25f, aAlpha);
    renderer.drawTextWithShadow("BUY", aBadgeX + 45.0f, aBadgeY + 9.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    // Back button
    float backW = 200.0f;
    float backH = 45.0f;
    float backX = cx - backW * 0.5f;
    float backY = h * 0.82f;
    renderer.drawRect(backX, backY, backW, backH, 0.45f, 0.2f, 0.2f, 0.9f);
    renderer.drawRect(backX, backY, backW, 3.0f, 0.7f, 0.3f, 0.3f, 1.0f);
    renderer.drawTextWithShadow("BACK", cx, backY + 14.0f, 2.3f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

void MenuScreen::renderSettings(Engine::Renderer& renderer, int screenW, int screenH, float masterVolume) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Background
    renderer.drawRect(0.0f, 0.0f, w, h, 0.06f, 0.07f, 0.09f, 1.0f);

    // Title Bar
    float titleW = 460.0f;
    float titleH = 65.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.10f;

    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.85f, 0.65f, 0.15f, 0.9f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.35f, 0.38f, 0.45f, 1.0f);
    renderer.drawRect(titleX + 15.0f, titleY + titleH - 10.0f, titleW - 30.0f, 4.0f, 0.95f, 0.85f, 0.3f, 0.9f);
    renderer.drawTextWithShadow("SETTINGS & CONTROLS", cx, titleY + 20.0f, 2.8f, 1.0f, 0.9f, 0.3f, 1.0f, true);

    // Audio Setting Button: Sound FX toggle
    float settingW = 480.0f;
    float settingH = 60.0f;
    float settingX = cx - settingW * 0.5f;
    float audioY = h * 0.30f;

    renderer.drawRect(settingX, audioY, settingW, settingH, 0.14f, 0.16f, 0.20f, 0.95f);
    bool soundOn = (masterVolume > 0.01f);
    renderer.drawRect(settingX, audioY, 12.0f, settingH, soundOn ? 0.2f : 0.8f, soundOn ? 0.8f : 0.2f, 0.2f, 1.0f);
    renderer.drawTextWithShadow("SOUND EFFECTS", settingX + 25.0f, audioY + 20.0f, 2.2f, 1.0f, 1.0f, 1.0f, 1.0f, false);

    // Audio status badge
    float badgeW = 120.0f;
    float badgeH = 38.0f;
    float badgeX = settingX + settingW - badgeW - 15.0f;
    float badgeY = audioY + (settingH - badgeH) * 0.5f;
    if (soundOn) {
        renderer.drawRect(badgeX, badgeY, badgeW, badgeH, 0.2f, 0.65f, 0.3f, 0.9f);
        renderer.drawTextWithShadow("ENABLED", badgeX + badgeW * 0.5f, badgeY + 11.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    } else {
        renderer.drawRect(badgeX, badgeY, badgeW, badgeH, 0.65f, 0.2f, 0.2f, 0.9f);
        renderer.drawTextWithShadow("MUTED", badgeX + badgeW * 0.5f, badgeY + 11.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, true);
    }

    // Controls Info Card
    float controlsY = h * 0.46f;
    renderer.drawRect(settingX, controlsY, settingW, 90.0f, 0.14f, 0.16f, 0.20f, 0.95f);
    renderer.drawRect(settingX, controlsY, 12.0f, 90.0f, 0.3f, 0.6f, 0.95f, 1.0f);
    renderer.drawTextWithShadow("CONTROLS: DUAL VIRTUAL STICK", settingX + 25.0f, controlsY + 18.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, false);
    renderer.drawTextWithShadow("LEFT STICK: MOVE & RUN", settingX + 25.0f, controlsY + 44.0f, 1.7f, 0.7f, 0.85f, 1.0f, 1.0f, false);
    renderer.drawTextWithShadow("RIGHT STICK: AIM & AUTO-FIRE", settingX + 25.0f, controlsY + 64.0f, 1.7f, 0.7f, 0.85f, 1.0f, 1.0f, false);

    // About/Credits Card
    float aboutY = h * 0.66f;
    renderer.drawRect(settingX, aboutY, settingW, 65.0f, 0.14f, 0.16f, 0.20f, 0.95f);
    renderer.drawRect(settingX, aboutY, 12.0f, 65.0f, 0.9f, 0.75f, 0.2f, 1.0f);
    renderer.drawTextWithShadow("ZOMASUR VADH - V1.0 MOBILE BUILD", settingX + 25.0f, aboutY + 16.0f, 2.0f, 1.0f, 0.85f, 0.2f, 1.0f, false);
    renderer.drawTextWithShadow("THE DEAD RISE. INDIA FIGHTS BACK.", settingX + 25.0f, aboutY + 40.0f, 1.6f, 0.75f, 0.75f, 0.8f, 1.0f, false);

    // Back button
    float backW = 200.0f;
    float backH = 45.0f;
    float backX = cx - backW * 0.5f;
    float backY = h * 0.83f;
    renderer.drawRect(backX, backY, backW, backH, 0.45f, 0.2f, 0.2f, 0.9f);
    renderer.drawRect(backX, backY, backW, 3.0f, 0.7f, 0.3f, 0.3f, 1.0f);
    renderer.drawTextWithShadow("BACK", cx, backY + 14.0f, 2.3f, 1.0f, 1.0f, 1.0f, 1.0f, true);

    renderer.endScreenSpace();
}

MenuAction MenuScreen::handleTouch(Game::GameState currentState, float x, float y, int screenW, int screenH) {
    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    switch (currentState) {
        case Game::GameState::MAIN_MENU: {
            float btnW = 340.0f;
            float btnH = 55.0f;
            float btnX = cx - btnW * 0.5f;
            float startY = h * 0.35f;
            float spacing = 75.0f;

            if (Engine::Rect(btnX, startY, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::NEW_GAME;
            }
            if (mHasSaveData && Engine::Rect(btnX, startY + spacing, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::CONTINUE;
            }
            if (Engine::Rect(btnX, startY + spacing * 2.0f, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::SETTINGS;
            }
            if (Engine::Rect(btnX, startY + spacing * 3.0f, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::EXIT;
            }
            break;
        }

        case Game::GameState::CHARACTER_SELECT: {
            float cardW = 180.0f;
            float cardH = 220.0f;
            float maleX = w * 0.28f - cardW * 0.5f;
            float maleY = h * 0.38f;
            float femaleX = w * 0.72f - cardW * 0.5f;
            float femaleY = h * 0.38f;

            if (Engine::Rect(maleX, maleY, cardW, cardH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                mSelectedCharacter = 0;
                return MenuAction::SELECT_MALE;
            }
            if (Engine::Rect(femaleX, femaleY, cardW, cardH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                mSelectedCharacter = 1;
                return MenuAction::SELECT_FEMALE;
            }

            float backW = 200.0f;
            float backH = 45.0f;
            float backX = cx - backW * 0.5f;
            float backY = h * 0.85f;
            if (Engine::Rect(backX, backY, backW, backH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::BACK;
            }
            break;
        }

        case Game::GameState::LEVEL_SELECT: {
            float btnW = 460.0f;
            float btnH = 55.0f;
            float btnX = cx - btnW * 0.5f;
            float startY = h * 0.22f;
            float spacing = 70.0f;

            if (Engine::Rect(btnX, startY, btnW, btnH).contains(x, y)) {
                if (mUnlockedLevels >= 1) {
                    Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                    return MenuAction::SELECT_LEVEL_1;
                }
            }
            if (Engine::Rect(btnX, startY + spacing, btnW, btnH).contains(x, y)) {
                if (mUnlockedLevels >= 2) {
                    Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                    return MenuAction::SELECT_LEVEL_2;
                }
            }
            if (Engine::Rect(btnX, startY + spacing * 2.0f, btnW, btnH).contains(x, y)) {
                if (mUnlockedLevels >= 3) {
                    Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                    return MenuAction::SELECT_LEVEL_3;
                }
            }
            if (Engine::Rect(btnX, startY + spacing * 3.0f, btnW, btnH).contains(x, y)) {
                if (mUnlockedLevels >= 4) {
                    Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                    return MenuAction::SELECT_LEVEL_4;
                }
            }

            float btnBW = 160.0f;
            float btnBH = 45.0f;
            float backX = cx - 180.0f;
            float shopX = cx + 20.0f;
            float bottomY = startY + 4.0f * spacing + 15.0f;
            if (bottomY + btnBH > h - 15.0f) bottomY = h - 60.0f;

            if (Engine::Rect(backX, bottomY, btnBW, btnBH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::BACK;
            }
            if (Engine::Rect(shopX, bottomY, btnBW, btnBH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::OPEN_SHOP;
            }
            break;
        }

        case Game::GameState::PAUSED: {
            float dialogH = 340.0f;
            float dialogY = h * 0.22f;
            float btnW = 320.0f;
            float btnH = 50.0f;
            float btnX = cx - btnW * 0.5f;
            float startY = dialogY + 80.0f;
            float spacing = 68.0f;

            if (Engine::Rect(btnX, startY, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::RESUME;
            }
            if (Engine::Rect(btnX, startY + spacing, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::RESTART;
            }
            if (Engine::Rect(btnX, startY + spacing * 2.0f, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::MAIN_MENU;
            }
            break;
        }

        case Game::GameState::SHOP: {
            float cardW = 320.0f;
            float cardH = 95.0f;
            float leftColX = cx - cardW - 15.0f;
            float rightColX = cx + 15.0f;
            float row1Y = h * 0.18f;
            float row2Y = h * 0.36f;

            if (Engine::Rect(leftColX, row1Y, cardW, cardH).contains(x, y)) {
                return MenuAction::BUY_WEAPON_SHOTGUN;
            }
            if (Engine::Rect(rightColX, row1Y, cardW, cardH).contains(x, y)) {
                return MenuAction::BUY_WEAPON_RIFLE;
            }
            if (Engine::Rect(leftColX, row2Y, cardW, cardH).contains(x, y)) {
                return MenuAction::BUY_WEAPON_SNIPER;
            }
            if (Engine::Rect(rightColX, row2Y, cardW, cardH).contains(x, y)) {
                return MenuAction::BUY_WEAPON_LMG;
            }

            // Consumables
            float itemRowY = h * 0.56f;
            float itemCardH = 80.0f;
            if (Engine::Rect(leftColX, itemRowY, cardW, itemCardH).contains(x, y)) {
                return MenuAction::BUY_ITEM_HEALTH;
            }
            if (Engine::Rect(rightColX, itemRowY, cardW, itemCardH).contains(x, y)) {
                return MenuAction::BUY_ITEM_AMMO;
            }

            // Back button
            float backW = 200.0f;
            float backH = 45.0f;
            float backX = cx - backW * 0.5f;
            float backY = h * 0.82f;
            if (Engine::Rect(backX, backY, backW, backH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::BACK;
            }
            break;
        }

        case Game::GameState::SETTINGS: {
            float settingW = 480.0f;
            float settingH = 60.0f;
            float settingX = cx - settingW * 0.5f;
            float audioY = h * 0.30f;

            if (Engine::Rect(settingX, audioY, settingW, settingH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::TOGGLE_SOUND;
            }

            float backW = 200.0f;
            float backH = 45.0f;
            float backX = cx - backW * 0.5f;
            float backY = h * 0.83f;
            if (Engine::Rect(backX, backY, backW, backH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::BACK;
            }
            break;
        }

        case Game::GameState::GAME_OVER: {
            float btnW = 320.0f;
            float btnH = 55.0f;
            float btnX = cx - btnW * 0.5f;

            if (Engine::Rect(btnX, h * 0.60f, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::RESTART;
            }
            if (Engine::Rect(btnX, h * 0.72f, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::MAIN_MENU;
            }
            break;
        }

        case Game::GameState::MISSION_COMPLETE: {
            float btnW = 320.0f;
            float btnH = 55.0f;
            float btnX = cx - btnW * 0.5f;

            if (Engine::Rect(btnX, h * 0.60f, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::NEXT_MISSION;
            }
            if (Engine::Rect(btnX, h * 0.72f, btnW, btnH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::MAIN_MENU;
            }
            break;
        }

        default:
            break;
    }

    return MenuAction::NONE;
}

} // namespace UI
