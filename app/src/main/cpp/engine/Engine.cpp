#include "Engine.h"
#include "Log.h"
#include <algorithm>

namespace Engine {

Engine::Engine() {
}

Engine::~Engine() {
    shutdown();
}

bool Engine::init(struct android_app* app) {
    mApp = app;
    mIsRunning = true;

    if (mApp->activity && mApp->activity->internalDataPath) {
        mSaveFilePath = Game::SaveManager::getDefaultSavePath(mApp->activity->internalDataPath);
        bool hasSave = Game::SaveManager::hasSaveFile(mSaveFilePath);
        mMenuScreen.setHasSaveData(hasSave);
        if (hasSave) {
            mSaveData = Game::SaveManager::load(mSaveFilePath);
            mUnlockedLevels = std::max(1, mSaveData.unlockedLevels);
            mSelectedCharacter = mSaveData.selectedCharacter;
            mMenuScreen.setSelectedCharacter(mSelectedCharacter);
        }
    }

    LOGI("Engine initialized with android_app %p", mApp);
    return true;
}

void Engine::shutdown() {
    if (!mIsInitialized) return;

    saveGameProgress();
    termDisplay();
    AudioManager::getInstance().shutdown();
    mRenderer.shutdown();

    mIsInitialized = false;
    LOGI("Engine shut down cleanly");
}

bool Engine::initDisplay() {
    if (!mApp->window) {
        LOGE("Cannot init display: mApp->window is null");
        return false;
    }

    // 1. Get Display
    mDisplay = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (mDisplay == EGL_NO_DISPLAY) {
        LOGE("eglGetDisplay failed");
        return false;
    }

    // 2. Initialize EGL
    EGLint major = 0, minor = 0;
    if (!eglInitialize(mDisplay, &major, &minor)) {
        LOGE("eglInitialize failed");
        return false;
    }
    LOGI("EGL initialized: version %d.%d", major, minor);

    // 3. Configure Attributes
    const EGLint attribs[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_BLUE_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_RED_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 16,
        EGL_NONE
    };

    EGLint numConfigs = 0;
    if (!eglChooseConfig(mDisplay, attribs, &mConfig, 1, &numConfigs) || numConfigs <= 0) {
        LOGE("eglChooseConfig failed");
        return false;
    }

    // 4. Set Native Window Format
    EGLint format = 0;
    eglGetConfigAttrib(mDisplay, mConfig, EGL_NATIVE_VISUAL_ID, &format);
    ANativeWindow_setBuffersGeometry(mApp->window, 0, 0, format);

    // 5. Create Surface
    mSurface = eglCreateWindowSurface(mDisplay, mConfig, mApp->window, nullptr);
    if (mSurface == EGL_NO_SURFACE) {
        LOGE("eglCreateWindowSurface failed");
        return false;
    }

    // 6. Create Context
    const EGLint contextAttribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 2,
        EGL_NONE
    };

    mContext = eglCreateContext(mDisplay, mConfig, EGL_NO_CONTEXT, contextAttribs);
    if (mContext == EGL_NO_CONTEXT) {
        LOGE("eglCreateContext failed");
        return false;
    }

    // 7. Make Current
    if (!eglMakeCurrent(mDisplay, mSurface, mSurface, mContext)) {
        LOGE("eglMakeCurrent failed");
        return false;
    }

    // 8. Query Dimensions
    eglQuerySurface(mDisplay, mSurface, EGL_WIDTH, &mWidth);
    eglQuerySurface(mDisplay, mSurface, EGL_HEIGHT, &mHeight);
    LOGI("EGL Surface created: %dx%d", mWidth, mHeight);

    // 9. Initialize Subsystems
    if (!mRenderer.init(mWidth, mHeight)) {
        LOGE("Renderer init failed");
        return false;
    }

    TextureManager::getInstance().init();

    if (mApp->activity && mApp->activity->assetManager) {
        AssetManager::getInstance().init(mApp->activity->assetManager);
    }

    AudioManager::getInstance().init();

    mGameUI.init(mWidth, mHeight);
    mWorld.init(mWidth, mHeight);

    mTimer.reset();
    mIsInitialized = true;
    mSurfaceLost = false;

    return true;
}

void Engine::termDisplay() {
    TextureManager::getInstance().shutdown();
    if (mDisplay != EGL_NO_DISPLAY) {
        eglMakeCurrent(mDisplay, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (mContext != EGL_NO_CONTEXT) {
            eglDestroyContext(mDisplay, mContext);
            mContext = EGL_NO_CONTEXT;
        }
        if (mSurface != EGL_NO_SURFACE) {
            eglDestroySurface(mDisplay, mSurface);
            mSurface = EGL_NO_SURFACE;
        }
        eglTerminate(mDisplay);
        mDisplay = EGL_NO_DISPLAY;
    }
    mSurfaceLost = true;
    LOGI("EGL display terminated");
}

void Engine::setState(Game::GameState newState) {
    if (mCurrentState == newState) return;

    LOGI("GameState changed: %d -> %d", static_cast<int>(mCurrentState), static_cast<int>(newState));
    mCurrentState = newState;

    if (mCurrentState == Game::GameState::PLAYING) {
        mTimer.reset();
    }
}

void Engine::fixedUpdate(float dt) {
    if (mCurrentState == Game::GameState::PLAYING) {
        // Feed input to World
        mWorld.handlePlayerInput(
            mGameUI.getMoveDirection(),
            mGameUI.isSprintPressed(),
            mGameUI.getAimDirection(),
            mGameUI.isFirePressed(),
            mGameUI.isReloadPressed(),
            mGameUI.isSwitchWeaponPressed()
        );

        mWorld.update(dt);

        if (mWorld.isGameOver()) {
            mSaveData.totalDeaths++;
            setState(Game::GameState::GAME_OVER);
        } else if (mWorld.isMissionComplete()) {
            setState(Game::GameState::MISSION_COMPLETE);
            int currentLevel = mWorld.getMissionManager().getCurrentLevelIndex() + 1;
            if (currentLevel >= mUnlockedLevels && mUnlockedLevels < mWorld.getMissionManager().getLevelCount()) {
                mUnlockedLevels = currentLevel + 1;
            }
            mSaveData.totalMissionsCompleted++;
            saveGameProgress();
        } else if (mGameUI.isPausePressed()) {
            setState(Game::GameState::PAUSED);
        }
    }
}

void Engine::update(float dt) {
    mGameUI.update();

    switch (mCurrentState) {
        case Game::GameState::SPLASH: {
            mSplashTimer += dt;
            if (mSplashTimer >= 2.0f) {
                setState(Game::GameState::MAIN_MENU);
            }
            break;
        }

        case Game::GameState::MAIN_MENU:
        case Game::GameState::CHARACTER_SELECT:
        case Game::GameState::LEVEL_SELECT:
        case Game::GameState::PAUSED:
        case Game::GameState::GAME_OVER:
        case Game::GameState::MISSION_COMPLETE:
        case Game::GameState::SHOP:
        case Game::GameState::SETTINGS:
            break;

        case Game::GameState::PLAYING: {
            // Fixed timestep physics / gameplay loop
            mAccumulator += dt;
            while (mAccumulator >= FIXED_TIMESTEP) {
                fixedUpdate(FIXED_TIMESTEP);
                mAccumulator -= FIXED_TIMESTEP;
            }
            break;
        }

        default:
            break;
    }
}

void Engine::render() {
    if (!isSurfaceReady()) {
        return;
    }

    mRenderer.beginFrame();

    switch (mCurrentState) {
        case Game::GameState::SPLASH: {
            // Splash screen: Dark background, large red logo rectangle with gold accent
            mRenderer.beginScreenSpace();
            float w = static_cast<float>(mWidth);
            float h = static_cast<float>(mHeight);
            mRenderer.drawRect(0.0f, 0.0f, w, h, 0.05f, 0.05f, 0.08f, 1.0f);

            float logoW = 480.0f;
            float logoH = 120.0f;
            float logoX = (w - logoW) * 0.5f;
            float logoY = (h - logoH) * 0.5f;

            mRenderer.drawRect(logoX - 4.0f, logoY - 4.0f, logoW + 8.0f, logoH + 8.0f, 0.9f, 0.75f, 0.2f, 1.0f);
            mRenderer.drawRect(logoX, logoY, logoW, logoH, 0.8f, 0.12f, 0.12f, 1.0f);
            // Inner brand stripe
            mRenderer.drawRect(logoX + 20.0f, logoY + logoH - 18.0f, logoW - 40.0f, 6.0f, 1.0f, 0.9f, 0.3f, 1.0f);

            mRenderer.drawTextWithShadow("ZOMASUR VADH", w * 0.5f, logoY + 28.0f, 4.2f, 1.0f, 0.95f, 0.25f, 1.0f, true);
            mRenderer.drawTextWithShadow("THE DEAD RISE. INDIA FIGHTS BACK.", w * 0.5f, logoY + 74.0f, 2.0f, 1.0f, 1.0f, 1.0f, 1.0f, true);
            mRenderer.drawTextWithShadow("INITIALIZING NATIVE ENGINE...", w * 0.5f, h * 0.82f, 2.0f, 0.6f, 0.7f, 0.8f, 0.8f, true);

            mRenderer.endScreenSpace();
            break;
        }

        case Game::GameState::MAIN_MENU: {
            mMenuScreen.renderMainMenu(mRenderer, mWidth, mHeight);
            break;
        }

        case Game::GameState::CHARACTER_SELECT:
            mMenuScreen.renderCharacterSelect(mRenderer, mWidth, mHeight);
            break;

        case Game::GameState::LEVEL_SELECT:
            mMenuScreen.renderLevelSelect(mRenderer, mWidth, mHeight, mUnlockedLevels);
            break;

        case Game::GameState::SHOP:
            mMenuScreen.renderShop(mRenderer, mWidth, mHeight, mWorld.getCoins(), mShop);
            break;

        case Game::GameState::SETTINGS:
            mMenuScreen.renderSettings(mRenderer, mWidth, mHeight, AudioManager::getInstance().getMasterVolume());
            break;

        case Game::GameState::PLAYING: {
            mWorld.render(mRenderer);
            mGameUI.render(mRenderer, mWorld.getPlayer(),
                           mWorld.getCurrentWave(),
                           mWorld.getZombiesKilled(),
                           mWorld.getCoins(),
                           mWorld.isObjectiveComplete());
            break;
        }

        case Game::GameState::PAUSED: {
            // Render world behind pause menu
            mWorld.render(mRenderer);
            mMenuScreen.renderPauseMenu(mRenderer, mWidth, mHeight);
            break;
        }

        case Game::GameState::GAME_OVER: {
            mWorld.render(mRenderer);
            mMenuScreen.renderGameOver(mRenderer, mWidth, mHeight,
                                       mWorld.getZombiesKilled(),
                                       mWorld.getCurrentWave(),
                                       mWorld.getCoins());
            break;
        }

        case Game::GameState::MISSION_COMPLETE: {
            mWorld.render(mRenderer);
            mMenuScreen.renderMissionComplete(mRenderer, mWidth, mHeight,
                                              mWorld.getZombiesKilled(),
                                              mWorld.getCurrentWave(),
                                              mWorld.getCoins());
            break;
        }

        default:
            break;
    }

    mRenderer.endFrame();

    if (!eglSwapBuffers(mDisplay, mSurface)) {
        EGLint err = eglGetError();
        if (err == EGL_BAD_SURFACE || err == EGL_CONTEXT_LOST) {
            LOGW("eglSwapBuffers returned %d, surface lost", err);
            termDisplay();
        }
    }
}

int32_t Engine::handleInput(const AInputEvent* event) {
    if (AInputEvent_getType(event) == AINPUT_EVENT_TYPE_MOTION) {
        int32_t action = AMotionEvent_getAction(event);
        int32_t actionMasked = action & AMOTION_EVENT_ACTION_MASK;
        int32_t pointerIndex = (action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;

        int pointerId = AMotionEvent_getPointerId(event, pointerIndex);
        float x = AMotionEvent_getX(event, pointerIndex);
        float y = AMotionEvent_getY(event, pointerIndex);

        // Feed to InputManager
        InputManager::getInstance().processInputEvent(event);

        if (mCurrentState == Game::GameState::PLAYING) {
            if (actionMasked == AMOTION_EVENT_ACTION_DOWN || actionMasked == AMOTION_EVENT_ACTION_POINTER_DOWN) {
                mGameUI.handleTouchDown(pointerId, x, y);
            } else if (actionMasked == AMOTION_EVENT_ACTION_MOVE) {
                size_t pointerCount = AMotionEvent_getPointerCount(event);
                for (size_t i = 0; i < pointerCount; ++i) {
                    mGameUI.handleTouchMove(
                        AMotionEvent_getPointerId(event, i),
                        AMotionEvent_getX(event, i),
                        AMotionEvent_getY(event, i)
                    );
                }
            } else if (actionMasked == AMOTION_EVENT_ACTION_UP || actionMasked == AMOTION_EVENT_ACTION_POINTER_UP) {
                mGameUI.handleTouchUp(pointerId);
            }
            return 1;
        } else {
            // Menus touch processing
            if (actionMasked == AMOTION_EVENT_ACTION_UP || actionMasked == AMOTION_EVENT_ACTION_DOWN) {
                if (actionMasked == AMOTION_EVENT_ACTION_UP) {
                    UI::MenuAction act = mMenuScreen.handleTouch(mCurrentState, x, y, mWidth, mHeight);
                    switch (act) {
                        case UI::MenuAction::NEW_GAME:
                            setState(Game::GameState::CHARACTER_SELECT);
                            break;
                        case UI::MenuAction::CONTINUE:
                            loadGameProgress();
                            setState(Game::GameState::PLAYING);
                            break;
                        case UI::MenuAction::SELECT_MALE:
                            mSelectedCharacter = 0;
                            mWorld.getPlayer().setCharacterType(0);
                            setState(Game::GameState::LEVEL_SELECT);
                            break;
                        case UI::MenuAction::SELECT_FEMALE:
                            mSelectedCharacter = 1;
                            mWorld.getPlayer().setCharacterType(1);
                            setState(Game::GameState::LEVEL_SELECT);
                            break;
                        case UI::MenuAction::SELECT_LEVEL_1:
                            mWorld.loadLevel(0);
                            setState(Game::GameState::PLAYING);
                            break;
                        case UI::MenuAction::SELECT_LEVEL_2:
                            if (mUnlockedLevels >= 2) { mWorld.loadLevel(1); setState(Game::GameState::PLAYING); }
                            break;
                        case UI::MenuAction::SELECT_LEVEL_3:
                            if (mUnlockedLevels >= 3) { mWorld.loadLevel(2); setState(Game::GameState::PLAYING); }
                            break;
                        case UI::MenuAction::SELECT_LEVEL_4:
                            if (mUnlockedLevels >= 4) { mWorld.loadLevel(3); setState(Game::GameState::PLAYING); }
                            break;
                        case UI::MenuAction::BACK:
                            if (mCurrentState == Game::GameState::SHOP || mCurrentState == Game::GameState::SETTINGS) {
                                setState(mPreviousState);
                            } else {
                                setState(Game::GameState::MAIN_MENU);
                            }
                            break;
                        case UI::MenuAction::SETTINGS:
                            mPreviousState = mCurrentState;
                            setState(Game::GameState::SETTINGS);
                            break;
                        case UI::MenuAction::EXIT:
                            mIsRunning = false;
                            if (mApp->activity) {
                                ANativeActivity_finish(mApp->activity);
                            }
                            break;
                        case UI::MenuAction::RESUME:
                            setState(Game::GameState::PLAYING);
                            break;
                        case UI::MenuAction::RESTART:
                            mWorld.restart();
                            setState(Game::GameState::PLAYING);
                            break;
                        case UI::MenuAction::MAIN_MENU:
                            setState(Game::GameState::MAIN_MENU);
                            break;
                        case UI::MenuAction::NEXT_MISSION:
                            if (mWorld.getMissionManager().advanceToNextLevel()) {
                                mWorld.loadLevel(mWorld.getMissionManager().getCurrentLevelIndex());
                                setState(Game::GameState::PLAYING);
                            } else {
                                setState(Game::GameState::MAIN_MENU);
                            }
                            break;
                        case UI::MenuAction::OPEN_SHOP:
                            mPreviousState = mCurrentState;
                            setState(Game::GameState::SHOP);
                            break;
                        case UI::MenuAction::TOGGLE_SOUND: {
                            float vol = AudioManager::getInstance().getMasterVolume();
                            AudioManager::getInstance().setMasterVolume(vol > 0.01f ? 0.0f : 1.0f);
                            break;
                        }
                        case UI::MenuAction::BUY_WEAPON_SHOTGUN:
                            if (mShop.canBuyWeapon(Game::WeaponType::SHOTGUN, mWorld.getCoins())) {
                                mWorld.getPlayer().addCoins(-mShop.getWeaponPrice(Game::WeaponType::SHOTGUN));
                                mShop.unlockWeapon(Game::WeaponType::SHOTGUN);
                                mWorld.getPlayer().addWeapon(Game::Weapon::createWeapon(Game::WeaponType::SHOTGUN));
                                AudioManager::getInstance().playSound(SoundId::PICKUP);
                            }
                            break;
                        case UI::MenuAction::BUY_WEAPON_RIFLE:
                            if (mShop.canBuyWeapon(Game::WeaponType::ASSAULT_RIFLE, mWorld.getCoins())) {
                                mWorld.getPlayer().addCoins(-mShop.getWeaponPrice(Game::WeaponType::ASSAULT_RIFLE));
                                mShop.unlockWeapon(Game::WeaponType::ASSAULT_RIFLE);
                                mWorld.getPlayer().addWeapon(Game::Weapon::createWeapon(Game::WeaponType::ASSAULT_RIFLE));
                                AudioManager::getInstance().playSound(SoundId::PICKUP);
                            }
                            break;
                        case UI::MenuAction::BUY_WEAPON_SNIPER:
                            if (mShop.canBuyWeapon(Game::WeaponType::SNIPER, mWorld.getCoins())) {
                                mWorld.getPlayer().addCoins(-mShop.getWeaponPrice(Game::WeaponType::SNIPER));
                                mShop.unlockWeapon(Game::WeaponType::SNIPER);
                                mWorld.getPlayer().addWeapon(Game::Weapon::createWeapon(Game::WeaponType::SNIPER));
                                AudioManager::getInstance().playSound(SoundId::PICKUP);
                            }
                            break;
                        case UI::MenuAction::BUY_WEAPON_LMG:
                            if (mShop.canBuyWeapon(Game::WeaponType::LMG, mWorld.getCoins())) {
                                mWorld.getPlayer().addCoins(-mShop.getWeaponPrice(Game::WeaponType::LMG));
                                mShop.unlockWeapon(Game::WeaponType::LMG);
                                mWorld.getPlayer().addWeapon(Game::Weapon::createWeapon(Game::WeaponType::LMG));
                                AudioManager::getInstance().playSound(SoundId::PICKUP);
                            }
                            break;
                        case UI::MenuAction::BUY_ITEM_HEALTH:
                            if (mWorld.getCoins() >= 50) {
                                mWorld.getPlayer().addCoins(-50);
                                mWorld.getPlayer().heal(50.0f);
                                AudioManager::getInstance().playSound(SoundId::PICKUP);
                            }
                            break;
                        case UI::MenuAction::BUY_ITEM_AMMO:
                            if (mWorld.getCoins() >= 30) {
                                mWorld.getPlayer().addCoins(-30);
                                if (mWorld.getPlayer().getCurrentWeapon()) {
                                    mWorld.getPlayer().getCurrentWeapon()->addAmmo(60);
                                }
                                AudioManager::getInstance().playSound(SoundId::RELOAD);
                            }
                            break;
                        case UI::MenuAction::NONE:
                        default:
                            break;
                    }
                }
                return 1;
            }
        }
    }

    return 0;
}

void Engine::handleAppCommand(int32_t cmd) {
    switch (cmd) {
        case APP_CMD_INIT_WINDOW:
            onInitWindow();
            break;
        case APP_CMD_TERM_WINDOW:
            onTermWindow();
            break;
        case APP_CMD_GAINED_FOCUS:
            onGainedFocus();
            break;
        case APP_CMD_LOST_FOCUS:
            onLostFocus();
            break;
        case APP_CMD_PAUSE:
            onPause();
            break;
        case APP_CMD_RESUME:
            onResume();
            break;
        case APP_CMD_SAVE_STATE:
            onSaveState();
            break;
        case APP_CMD_DESTROY:
            shutdown();
            break;
        default:
            break;
    }
}

void Engine::onInitWindow() {
    LOGI("Engine: APP_CMD_INIT_WINDOW");
    if (mApp->window) {
        initDisplay();
    }
}

void Engine::onTermWindow() {
    LOGI("Engine: APP_CMD_TERM_WINDOW");
    termDisplay();
}

void Engine::onGainedFocus() {
    LOGI("Engine: APP_CMD_GAINED_FOCUS");
    mHasFocus = true;
}

void Engine::onLostFocus() {
    LOGI("Engine: APP_CMD_LOST_FOCUS");
    mHasFocus = false;
    if (mCurrentState == Game::GameState::PLAYING) {
        setState(Game::GameState::PAUSED);
    }
}

void Engine::onPause() {
    LOGI("Engine: APP_CMD_PAUSE");
    if (mCurrentState == Game::GameState::PLAYING) {
        setState(Game::GameState::PAUSED);
    }
    saveGameProgress();
}

void Engine::onResume() {
    LOGI("Engine: APP_CMD_RESUME");
    mTimer.reset();
}

void Engine::onSaveState() {
    LOGI("Engine: APP_CMD_SAVE_STATE");
    saveGameProgress();
}

void Engine::saveGameProgress() {
    if (mSaveFilePath.empty()) return;

    mSaveData.coins = mWorld.getCoins();
    mSaveData.currentLevel = mWorld.getMissionManager().getCurrentLevelIndex() + 1;
    mSaveData.unlockedLevels = mUnlockedLevels;
    mSaveData.selectedCharacter = mSelectedCharacter;
    mSaveData.totalKills += mWorld.getZombiesKilled();
    if (mWorld.getZombiesKilled() > mSaveData.highScore) {
        mSaveData.highScore = mWorld.getZombiesKilled();
    }

    Game::SaveManager::save(mSaveData, mSaveFilePath);
    mMenuScreen.setHasSaveData(true);
}

void Engine::loadGameProgress() {
    if (mSaveFilePath.empty()) return;

    mSaveData = Game::SaveManager::load(mSaveFilePath);
    mUnlockedLevels = std::max(1, mSaveData.unlockedLevels);
    mSelectedCharacter = mSaveData.selectedCharacter;
    mMenuScreen.setSelectedCharacter(mSelectedCharacter);

    int levelIndex = std::clamp(mSaveData.currentLevel - 1, 0, mWorld.getMissionManager().getLevelCount() - 1);
    mWorld.loadLevel(levelIndex);
    mWorld.getPlayer().addCoins(mSaveData.coins);
    if (mSelectedCharacter == 1) {
        mWorld.getPlayer().setColor(0.25f, 0.6f, 0.95f, 1.0f);
    } else {
        mWorld.getPlayer().setColor(0.2f, 0.85f, 0.3f, 1.0f);
    }
}

} // namespace Engine
