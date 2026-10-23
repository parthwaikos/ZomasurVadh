#include <android_native_app_glue.h>
#include "Engine.h"
#include "Log.h"
#include "Timer.h"

static void engine_handle_cmd(struct android_app* app, int32_t cmd) {
    auto* engine = static_cast<Engine::Engine*>(app->userData);
    if (engine) {
        engine->handleAppCommand(cmd);
    }
}

static int32_t engine_handle_input(struct android_app* app, AInputEvent* event) {
    auto* engine = static_cast<Engine::Engine*>(app->userData);
    if (engine) {
        return engine->handleInput(event);
    }
    return 0;
}

void android_main(struct android_app* state) {
    LOGI("android_main entry point invoked");

    Engine::Engine& engine = Engine::Engine::getInstance();
    state->userData = &engine;
    state->onAppCmd = engine_handle_cmd;
    state->onInputEvent = engine_handle_input;

    if (!engine.init(state)) {
        LOGE("Failed to initialize Engine in android_main");
        return;
    }

    Engine::Timer frameTimer;
    frameTimer.reset();

    while (!state->destroyRequested && engine.isRunning()) {
        int ident;
        int events;
        struct android_poll_source* source = nullptr;

        // When surface is ready and window has focus, poll without blocking (timeout 0)
        // Otherwise wait for next event (-1) to conserve power and CPU
        int timeout = (engine.isSurfaceReady() && engine.hasFocus()) ? 0 : -1;

        // Use ALooper_pollOnce (ALooper_pollAll is obsoleted in NDK r28+)
        while ((ident = ALooper_pollOnce(timeout, nullptr, &events, (void**)&source)) >= 0) {
            if (source != nullptr) {
                source->process(state, source);
            }

            if (state->destroyRequested || !engine.isRunning()) {
                break;
            }
            // After first event, poll remaining without blocking
            timeout = 0;
        }

        if (state->destroyRequested || !engine.isRunning()) {
            break;
        }

        if (engine.isSurfaceReady()) {
            frameTimer.tick();
            float dt = frameTimer.getDeltaTime();

            engine.update(dt);
            engine.render();
        }
    }

    LOGI("android_main loop terminating, shutting down engine");
    engine.shutdown();
}
