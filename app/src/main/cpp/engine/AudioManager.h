#pragma once

#include <SLES/OpenSLES.h>
#include <SLES/OpenSLES_Android.h>
#include <string>

namespace Engine {

enum class SoundId {
    SHOOT,
    RELOAD,
    ZOMBIE_HIT,
    ZOMBIE_DEATH,
    PLAYER_HIT,
    PICKUP,
    MENU_CLICK
};

class AudioManager {
public:
    static AudioManager& getInstance() {
        static AudioManager instance;
        return instance;
    }

    bool init();
    void shutdown();
    void playSound(SoundId sound);
    void setMasterVolume(float volume);
    float getMasterVolume() const { return mMasterVolume; }

    const char* getSoundName(SoundId sound) const;

private:
    AudioManager() = default;
    ~AudioManager();
    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    SLObjectItf mEngineObject = nullptr;
    SLEngineItf mEngine = nullptr;
    SLObjectItf mOutputMixObject = nullptr;
    SLVolumeItf mOutputMixVolume = nullptr;

    float mMasterVolume = 1.0f;
    bool mInitialized = false;
};

} // namespace Engine
