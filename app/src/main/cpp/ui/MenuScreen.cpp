#include "MenuScreen.h"
#include "AudioManager.h"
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

    // Buttons
    float btnW = 340.0f;
    float btnH = 55.0f;
    float btnX = cx - btnW * 0.5f;
    float startY = h * 0.35f;
    float spacing = 75.0f;

    // 1. "New Game"
    renderer.drawRect(btnX, startY, btnW, btnH, 0.18f, 0.55f, 0.25f, 0.9f);
    renderer.drawRect(btnX, startY, btnW, 3.0f, 0.30f, 0.80f, 0.40f, 1.0f);

    // 2. "Continue"
    float contAlpha = mHasSaveData ? 0.9f : 0.35f;
    renderer.drawRect(btnX, startY + spacing, btnW, btnH, 0.20f, 0.40f, 0.70f, contAlpha);
    if (mHasSaveData) {
        renderer.drawRect(btnX, startY + spacing, btnW, 3.0f, 0.35f, 0.60f, 0.95f, 1.0f);
    }

    // 3. "Settings"
    renderer.drawRect(btnX, startY + spacing * 2.0f, btnW, btnH, 0.35f, 0.38f, 0.45f, 0.9f);
    renderer.drawRect(btnX, startY + spacing * 2.0f, btnW, 3.0f, 0.55f, 0.58f, 0.65f, 1.0f);

    // 4. "Exit"
    renderer.drawRect(btnX, startY + spacing * 3.0f, btnW, btnH, 0.65f, 0.20f, 0.20f, 0.9f);
    renderer.drawRect(btnX, startY + spacing * 3.0f, btnW, 3.0f, 0.85f, 0.35f, 0.35f, 1.0f);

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

    // Buttons
    float btnW = 320.0f;
    float btnH = 50.0f;
    float btnX = cx - btnW * 0.5f;
    float startY = dialogY + 80.0f;
    float spacing = 68.0f;

    // Resume
    renderer.drawRect(btnX, startY, btnW, btnH, 0.20f, 0.60f, 0.30f, 0.9f);
    // Restart
    renderer.drawRect(btnX, startY + spacing, btnW, btnH, 0.75f, 0.50f, 0.15f, 0.9f);
    // Main Menu
    renderer.drawRect(btnX, startY + spacing * 2.0f, btnW, btnH, 0.55f, 0.20f, 0.20f, 0.9f);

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

    // Stats display
    float statsW = 380.0f;
    float statsH = 130.0f;
    float statsX = cx - statsW * 0.5f;
    float statsY = h * 0.33f;

    renderer.drawRect(statsX, statsY, statsW, statsH, 0.12f, 0.12f, 0.14f, 0.95f);

    // Kills bar (red)
    float killPct = Engine::clamp(static_cast<float>(kills) / 40.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 20.0f, (statsW - 40.0f) * killPct, 18.0f, 0.85f, 0.2f, 0.2f, 0.9f);

    // Waves bar (orange)
    float wavePct = Engine::clamp(static_cast<float>(waves) / 10.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 54.0f, (statsW - 40.0f) * wavePct, 18.0f, 0.90f, 0.5f, 0.1f, 0.9f);

    // Coins bar (gold)
    float coinPct = Engine::clamp(static_cast<float>(coins) / 300.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 88.0f, (statsW - 40.0f) * coinPct, 18.0f, 0.95f, 0.8f, 0.1f, 0.9f);

    // Buttons
    float btnW = 320.0f;
    float btnH = 55.0f;
    float btnX = cx - btnW * 0.5f;

    // Retry button
    renderer.drawRect(btnX, h * 0.60f, btnW, btnH, 0.20f, 0.60f, 0.30f, 0.9f);
    // Main Menu button
    renderer.drawRect(btnX, h * 0.72f, btnW, btnH, 0.35f, 0.35f, 0.40f, 0.9f);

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

    // Stats display
    float statsW = 380.0f;
    float statsH = 130.0f;
    float statsX = cx - statsW * 0.5f;
    float statsY = h * 0.33f;

    renderer.drawRect(statsX, statsY, statsW, statsH, 0.12f, 0.14f, 0.12f, 0.95f);

    // Kills bar (red)
    float killPct = Engine::clamp(static_cast<float>(kills) / 40.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 20.0f, (statsW - 40.0f) * killPct, 18.0f, 0.85f, 0.2f, 0.2f, 0.9f);

    // Waves bar (orange)
    float wavePct = Engine::clamp(static_cast<float>(waves) / 10.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 54.0f, (statsW - 40.0f) * wavePct, 18.0f, 0.90f, 0.5f, 0.1f, 0.9f);

    // Coins bar (gold)
    float coinPct = Engine::clamp(static_cast<float>(coins) / 300.0f, 0.05f, 1.0f);
    renderer.drawRect(statsX + 20.0f, statsY + 88.0f, (statsW - 40.0f) * coinPct, 18.0f, 0.95f, 0.8f, 0.1f, 0.9f);

    // Buttons
    float btnW = 320.0f;
    float btnH = 55.0f;
    float btnX = cx - btnW * 0.5f;

    // Next Mission button
    renderer.drawRect(btnX, h * 0.60f, btnW, btnH, 0.18f, 0.55f, 0.85f, 0.9f);
    // Main Menu button
    renderer.drawRect(btnX, h * 0.72f, btnW, btnH, 0.35f, 0.35f, 0.40f, 0.9f);

    renderer.endScreenSpace();
}

void MenuScreen::renderCharacterSelect(Engine::Renderer& renderer, int screenW, int screenH) {
    renderer.beginScreenSpace();

    float w = static_cast<float>(screenW);
    float h = static_cast<float>(screenH);
    float cx = w * 0.5f;

    // Dark background
    renderer.drawRect(0.0f, 0.0f, w, h, 0.06f, 0.07f, 0.09f, 1.0f);

    // Title bar at top (colored rect representing "SELECT SURVIVOR")
    float titleW = 480.0f;
    float titleH = 75.0f;
    float titleX = cx - titleW * 0.5f;
    float titleY = h * 0.12f;

    renderer.drawRect(titleX - 3.0f, titleY - 3.0f, titleW + 6.0f, titleH + 6.0f, 0.85f, 0.65f, 0.15f, 0.9f);
    renderer.drawRect(titleX, titleY, titleW, titleH, 0.18f, 0.35f, 0.55f, 1.0f);
    renderer.drawRect(titleX + 15.0f, titleY + titleH - 10.0f, titleW - 30.0f, 4.0f, 0.95f, 0.85f, 0.3f, 0.9f);

    // Two side-by-side rectangles (character cards):
    float cardW = 160.0f;
    float cardH = 200.0f;

    // Left (male): green rect at (screenW*0.25-80, screenH*0.4, 160, 200) with smaller green indicator
    float maleX = w * 0.25f - 80.0f;
    float maleY = h * 0.4f;

    float maleAlpha = (mSelectedCharacter == 0) ? 1.0f : 0.4f;
    renderer.drawRect(maleX - 3.0f, maleY - 3.0f, cardW + 6.0f, cardH + 6.0f, 0.2f, 0.9f, 0.35f, maleAlpha);
    renderer.drawRect(maleX, maleY, cardW, cardH, 0.12f, 0.28f, 0.16f, 0.95f);
    renderer.drawRect(maleX + 35.0f, maleY + 30.0f, 90.0f, 90.0f, 0.2f, 0.85f, 0.3f, 1.0f);
    renderer.drawRect(maleX + 15.0f, maleY + 145.0f, cardW - 30.0f, 25.0f, 0.18f, 0.55f, 0.25f, 0.9f);

    // Right (female): blue rect at (screenW*0.75-80, screenH*0.4, 160, 200) with smaller blue indicator
    float femaleX = w * 0.75f - 80.0f;
    float femaleY = h * 0.4f;

    float femaleAlpha = (mSelectedCharacter == 1) ? 1.0f : 0.4f;
    renderer.drawRect(femaleX - 3.0f, femaleY - 3.0f, cardW + 6.0f, cardH + 6.0f, 0.3f, 0.65f, 0.95f, femaleAlpha);
    renderer.drawRect(femaleX, femaleY, cardW, cardH, 0.12f, 0.20f, 0.35f, 0.95f);
    renderer.drawRect(femaleX + 35.0f, femaleY + 30.0f, 90.0f, 90.0f, 0.25f, 0.6f, 0.95f, 1.0f);
    renderer.drawRect(femaleX + 15.0f, femaleY + 145.0f, cardW - 30.0f, 25.0f, 0.20f, 0.45f, 0.75f, 0.9f);

    // Back button
    float backW = 200.0f;
    float backH = 45.0f;
    float backX = cx - backW * 0.5f;
    float backY = h * 0.85f;
    renderer.drawRect(backX, backY, backW, backH, 0.45f, 0.2f, 0.2f, 0.9f);
    renderer.drawRect(backX, backY, backW, 3.0f, 0.7f, 0.3f, 0.3f, 1.0f);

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

    // 4 level buttons stacked vertically, each 400x60, centered:
    float btnW = 400.0f;
    float btnH = 60.0f;
    float btnX = cx - btnW * 0.5f;
    float startY = h * 0.24f;
    float spacing = 75.0f;

    struct LevelColor {
        float r, g, b;
    };
    LevelColor colors[4] = {
        {0.20f, 0.80f, 0.30f}, // Level 1: difficulty indicator green
        {0.90f, 0.85f, 0.20f}, // Level 2: yellow indicator
        {0.95f, 0.50f, 0.15f}, // Level 3: orange indicator
        {0.90f, 0.20f, 0.20f}  // Level 4: red indicator
    };

    for (int i = 0; i < 4; ++i) {
        float y = startY + static_cast<float>(i) * spacing;
        bool isUnlocked = (i + 1 <= unlockedLevels);

        // Button background
        renderer.drawRect(btnX, y, btnW, btnH, 0.15f, 0.18f, 0.22f, 0.95f);

        // Difficulty indicator bar on left
        renderer.drawRect(btnX, y, 16.0f, btnH, colors[i].r, colors[i].g, colors[i].b, 1.0f);

        // Name area
        renderer.drawRect(btnX + 30.0f, y + 10.0f, btnW - 50.0f, btnH - 20.0f, 0.22f, 0.26f, 0.32f, 0.85f);
        renderer.drawRect(btnX + 45.0f, y + 18.0f, 120.0f, btnH - 36.0f, colors[i].r * 0.8f, colors[i].g * 0.8f, colors[i].b * 0.8f, 0.9f);

        // Locked levels: gray overlay
        if (!isUnlocked) {
            renderer.drawRect(btnX, y, btnW, btnH, 0.04f, 0.04f, 0.05f, 0.75f);
            renderer.drawRect(btnX + btnW - 48.0f, y + 18.0f, 24.0f, 24.0f, 0.45f, 0.45f, 0.50f, 0.9f);
        }
    }

    // Back button
    float backW = 200.0f;
    float backH = 45.0f;
    float backX = cx - backW * 0.5f;
    float backY = startY + 4.0f * spacing + 15.0f;
    if (backY + backH > h - 15.0f) backY = h - 60.0f;
    renderer.drawRect(backX, backY, backW, backH, 0.45f, 0.2f, 0.2f, 0.9f);
    renderer.drawRect(backX, backY, backW, 3.0f, 0.7f, 0.3f, 0.3f, 1.0f);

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
            float cardW = 160.0f;
            float cardH = 200.0f;
            float maleX = w * 0.25f - 80.0f;
            float maleY = h * 0.4f;
            float femaleX = w * 0.75f - 80.0f;
            float femaleY = h * 0.4f;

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
            float btnW = 400.0f;
            float btnH = 60.0f;
            float btnX = cx - btnW * 0.5f;
            float startY = h * 0.24f;
            float spacing = 75.0f;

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

            float backW = 200.0f;
            float backH = 45.0f;
            float backX = cx - backW * 0.5f;
            float backY = startY + 4.0f * spacing + 15.0f;
            if (backY + backH > h - 15.0f) backY = h - 60.0f;
            if (Engine::Rect(backX, backY, backW, backH).contains(x, y)) {
                Engine::AudioManager::getInstance().playSound(Engine::SoundId::MENU_CLICK);
                return MenuAction::BACK;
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
