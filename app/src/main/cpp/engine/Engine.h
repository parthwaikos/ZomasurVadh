#pragma once

#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <android/native_window.h>
#include <android/native_activity.h>
#include <android_native_app_glue.h>

#include "Renderer.h"
#include "Timer.h"
#include "InputManager.h"
#include "AudioManager.h"
#include "AssetManager.h"
#include "TextureManager.h"
#include "GameState.h"
#include "GameWorld.h"
#include "GameUI.h"
#include "MenuScreen.h"
#include "SaveManager.h"
#include "Shop.h"

namespace Engine {

class Engine {
public:
    static Engine& getInstance() {
        static Engine instance;
        return instance;
    }

    bool init(struct android_app* app);
    void shutdown();

    bool initDisplay();
    void termDisplay();

    void update(float dt);
    void fixedUpdate(float dt);
    void render();

    void handleAppCommand(int32_t cmd);
    int32_t handleInput(const AInputEvent* event);

    void setState(Game::GameState newState);
    Game::GameState getState() const { return mCurrentState; }

    bool isRunning() const { return mIsRunning; }
    void setRunning(bool running) { mIsRunning = running; }

    bool hasFocus() const { return mHasFocus; }
    bool isSurfaceReady() const { return mSurface != EGL_NO_SURFACE && mContext != EGL_NO_CONTEXT; }

    int32_t getWidth() const { return mWidth; }
    int32_t getHeight() const { return mHeight; }

    Renderer& getRenderer() { return mRenderer; }
    Game::GameWorld& getWorld() { return mWorld; }

private:
    Engine();
    ~Engine();
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    void onInitWindow();
    void onTermWindow();
    void onGainedFocus();
    void onLostFocus();
    void onPause();
    void onResume();
    void onSaveState();

    void saveGameProgress();
    void loadGameProgress();

    struct android_app* mApp = nullptr;

    EGLDisplay mDisplay = EGL_NO_DISPLAY;
    EGLSurface mSurface = EGL_NO_SURFACE;
    EGLContext mContext = EGL_NO_CONTEXT;
    EGLConfig mConfig = nullptr;

    int32_t mWidth = 0;
    int32_t mHeight = 0;

    bool mHasFocus = false;
    bool mIsInitialized = false;
    bool mIsRunning = true;
    bool mSurfaceLost = false;

    Game::GameState mCurrentState = Game::GameState::SPLASH;
    Game::GameState mPreviousState = Game::GameState::MAIN_MENU;
    float mSplashTimer = 0.0f;

    Renderer mRenderer;
    Timer mTimer;
    Game::GameWorld mWorld;
    Game::Shop mShop;
    UI::GameUI mGameUI;
    UI::MenuScreen mMenuScreen;

    Game::SaveData mSaveData;
    std::string mSaveFilePath;

    int mSelectedCharacter = 0;
    int mUnlockedLevels = 1;

    float mAccumulator = 0.0f;
    static constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;
};

} // namespace Engine
