#pragma once

#include <android/input.h>
#include "MathUtils.h"
#include <array>

namespace Engine {

class Renderer;

struct TouchPoint {
    int id = -1;
    float x = 0.0f;
    float y = 0.0f;
    float startX = 0.0f;
    float startY = 0.0f;
    bool active = false;
};

class InputManager {
public:
    static constexpr int MAX_TOUCHES = 10;

    static InputManager& getInstance() {
        static InputManager instance;
        return instance;
    }

    bool processInputEvent(const AInputEvent* event);
    void reset();

    int getTouchCount() const;
    bool isTouched() const;
    const TouchPoint* getTouch(int index) const;
    const TouchPoint* getTouchById(int id) const;
    Vec2 getTouchPosition(int index = 0) const;

    Vec2 getTouchWorldPosition(int index, const Renderer& renderer) const;

private:
    InputManager();
    ~InputManager() = default;
    InputManager(const InputManager&) = delete;
    InputManager& operator=(const InputManager&) = delete;

    TouchPoint* findTouch(int id);
    TouchPoint* allocateTouch(int id);

    std::array<TouchPoint, MAX_TOUCHES> mTouches;
};

} // namespace Engine
