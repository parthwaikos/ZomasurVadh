#include "Timer.h"
#include <algorithm>

namespace Engine {

Timer::Timer() {
    reset();
}

void Timer::reset() {
    mStartTime = Clock::now();
    mLastFrameTime = mStartTime;
    mDeltaTime = 0.0f;
    mElapsedTime = 0.0f;
}

void Timer::tick() {
    TimePoint currentTime = Clock::now();
    std::chrono::duration<float> delta = currentTime - mLastFrameTime;
    mDeltaTime = delta.count();
    
    // Clamp delta time to avoid spiral of death / huge physics jumps during pauses/hitches
    if (mDeltaTime > 0.1f) {
        mDeltaTime = 0.1f;
    }
    
    std::chrono::duration<float> elapsed = currentTime - mStartTime;
    mElapsedTime = elapsed.count();
    
    mLastFrameTime = currentTime;
}

} // namespace Engine
