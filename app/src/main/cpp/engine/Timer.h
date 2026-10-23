#pragma once

#include <chrono>

namespace Engine {

class Timer {
public:
    Timer();

    void reset();
    void tick();

    float getDeltaTime() const { return mDeltaTime; }
    float getElapsedTime() const { return mElapsedTime; }

private:
    using Clock = std::chrono::steady_clock;
    using TimePoint = std::chrono::time_point<Clock>;

    TimePoint mStartTime;
    TimePoint mLastFrameTime;
    float mDeltaTime = 0.0f;
    float mElapsedTime = 0.0f;
};

} // namespace Engine
