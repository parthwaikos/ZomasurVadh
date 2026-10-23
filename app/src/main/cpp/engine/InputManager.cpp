#include "InputManager.h"
#include "Renderer.h"
#include "Log.h"

namespace Engine {

InputManager::InputManager() {
    reset();
}

void InputManager::reset() {
    for (auto& touch : mTouches) {
        touch.id = -1;
        touch.x = 0.0f;
        touch.y = 0.0f;
        touch.startX = 0.0f;
        touch.startY = 0.0f;
        touch.active = false;
    }
}

TouchPoint* InputManager::findTouch(int id) {
    for (auto& touch : mTouches) {
        if (touch.active && touch.id == id) {
            return &touch;
        }
    }
    return nullptr;
}

TouchPoint* InputManager::allocateTouch(int id) {
    // Check if it already exists
    TouchPoint* existing = findTouch(id);
    if (existing) {
        return existing;
    }

    // Find first inactive slot
    for (auto& touch : mTouches) {
        if (!touch.active) {
            touch.id = id;
            touch.active = true;
            return &touch;
        }
    }

    LOGW("Max touch points exceeded (limit: %d)", MAX_TOUCHES);
    return nullptr;
}

bool InputManager::processInputEvent(const AInputEvent* event) {
    int32_t eventType = AInputEvent_getType(event);
    if (eventType != AINPUT_EVENT_TYPE_MOTION) {
        return false;
    }

    int32_t action = AMotionEvent_getAction(event);
    int32_t actionMasked = action & AMOTION_EVENT_ACTION_MASK;
    int32_t pointerIndex = (action & AMOTION_EVENT_ACTION_POINTER_INDEX_MASK) >> AMOTION_EVENT_ACTION_POINTER_INDEX_SHIFT;

    switch (actionMasked) {
        case AMOTION_EVENT_ACTION_DOWN: {
            int pointerId = AMotionEvent_getPointerId(event, 0);
            float x = AMotionEvent_getX(event, 0);
            float y = AMotionEvent_getY(event, 0);

            TouchPoint* touch = allocateTouch(pointerId);
            if (touch) {
                touch->x = x;
                touch->y = y;
                touch->startX = x;
                touch->startY = y;
            }
            return true;
        }

        case AMOTION_EVENT_ACTION_POINTER_DOWN: {
            int pointerId = AMotionEvent_getPointerId(event, pointerIndex);
            float x = AMotionEvent_getX(event, pointerIndex);
            float y = AMotionEvent_getY(event, pointerIndex);

            TouchPoint* touch = allocateTouch(pointerId);
            if (touch) {
                touch->x = x;
                touch->y = y;
                touch->startX = x;
                touch->startY = y;
            }
            return true;
        }

        case AMOTION_EVENT_ACTION_MOVE: {
            size_t pointerCount = AMotionEvent_getPointerCount(event);
            for (size_t i = 0; i < pointerCount; ++i) {
                int pointerId = AMotionEvent_getPointerId(event, i);
                float x = AMotionEvent_getX(event, i);
                float y = AMotionEvent_getY(event, i);

                TouchPoint* touch = findTouch(pointerId);
                if (touch) {
                    touch->x = x;
                    touch->y = y;
                }
            }
            return true;
        }

        case AMOTION_EVENT_ACTION_POINTER_UP: {
            int pointerId = AMotionEvent_getPointerId(event, pointerIndex);
            TouchPoint* touch = findTouch(pointerId);
            if (touch) {
                touch->active = false;
                touch->id = -1;
            }
            return true;
        }

        case AMOTION_EVENT_ACTION_UP:
        case AMOTION_EVENT_ACTION_CANCEL: {
            reset();
            return true;
        }

        default:
            break;
    }

    return false;
}

int InputManager::getTouchCount() const {
    int count = 0;
    for (const auto& touch : mTouches) {
        if (touch.active) {
            count++;
        }
    }
    return count;
}

bool InputManager::isTouched() const {
    for (const auto& touch : mTouches) {
        if (touch.active) {
            return true;
        }
    }
    return false;
}

const TouchPoint* InputManager::getTouch(int index) const {
    int activeIndex = 0;
    for (const auto& touch : mTouches) {
        if (touch.active) {
            if (activeIndex == index) {
                return &touch;
            }
            activeIndex++;
        }
    }
    return nullptr;
}

const TouchPoint* InputManager::getTouchById(int id) const {
    for (const auto& touch : mTouches) {
        if (touch.active && touch.id == id) {
            return &touch;
        }
    }
    return nullptr;
}

Vec2 InputManager::getTouchPosition(int index) const {
    const TouchPoint* touch = getTouch(index);
    if (touch) {
        return Vec2(touch->x, touch->y);
    }
    return Vec2(0.0f, 0.0f);
}

Vec2 InputManager::getTouchWorldPosition(int index, const Renderer& renderer) const {
    const TouchPoint* touch = getTouch(index);
    if (touch) {
        return renderer.screenToWorld(Vec2(touch->x, touch->y));
    }
    return Vec2(0.0f, 0.0f);
}

} // namespace Engine
