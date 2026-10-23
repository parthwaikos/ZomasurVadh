#include "AudioManager.h"
#include "Log.h"
#include "MathUtils.h"

namespace Engine {

AudioManager::~AudioManager() {
    shutdown();
}

bool AudioManager::init() {
    if (mInitialized) {
        LOGI("AudioManager already initialized");
        return true;
    }

    SLresult result;

    // Create OpenSL ES engine
    result = slCreateEngine(&mEngineObject, 0, nullptr, 0, nullptr, nullptr);
    if (result != SL_RESULT_SUCCESS) {
        LOGE("Failed to create OpenSL ES engine object: %u", result);
        return false;
    }

    // Realize engine
    result = (*mEngineObject)->Realize(mEngineObject, SL_BOOLEAN_FALSE);
    if (result != SL_RESULT_SUCCESS) {
        LOGE("Failed to realize OpenSL ES engine: %u", result);
        (*mEngineObject)->Destroy(mEngineObject);
        mEngineObject = nullptr;
        return false;
    }

    // Get the engine interface
    result = (*mEngineObject)->GetInterface(mEngineObject, SL_IID_ENGINE, &mEngine);
    if (result != SL_RESULT_SUCCESS) {
        LOGE("Failed to get OpenSL ES engine interface: %u", result);
        (*mEngineObject)->Destroy(mEngineObject);
        mEngineObject = nullptr;
        return false;
    }

    // Create output mix
    const SLInterfaceID ids[1] = {SL_IID_VOLUME};
    const SLboolean req[1] = {SL_BOOLEAN_FALSE};
    result = (*mEngine)->CreateOutputMix(mEngine, &mOutputMixObject, 1, ids, req);
    if (result != SL_RESULT_SUCCESS) {
        LOGE("Failed to create OpenSL ES output mix: %u", result);
        (*mEngineObject)->Destroy(mEngineObject);
        mEngineObject = nullptr;
        mEngine = nullptr;
        return false;
    }

    // Realize output mix
    result = (*mOutputMixObject)->Realize(mOutputMixObject, SL_BOOLEAN_FALSE);
    if (result != SL_RESULT_SUCCESS) {
        LOGE("Failed to realize OpenSL ES output mix: %u", result);
        (*mOutputMixObject)->Destroy(mOutputMixObject);
        mOutputMixObject = nullptr;
        (*mEngineObject)->Destroy(mEngineObject);
        mEngineObject = nullptr;
        mEngine = nullptr;
        return false;
    }

    // Try to get volume interface from output mix (optional)
    (*mOutputMixObject)->GetInterface(mOutputMixObject, SL_IID_VOLUME, &mOutputMixVolume);

    mInitialized = true;
    LOGI("AudioManager initialized successfully with OpenSL ES");
    return true;
}

void AudioManager::shutdown() {
    if (!mInitialized) {
        return;
    }

    if (mOutputMixObject) {
        (*mOutputMixObject)->Destroy(mOutputMixObject);
        mOutputMixObject = nullptr;
        mOutputMixVolume = nullptr;
    }

    if (mEngineObject) {
        (*mEngineObject)->Destroy(mEngineObject);
        mEngineObject = nullptr;
        mEngine = nullptr;
    }

    mInitialized = false;
    LOGI("AudioManager shutdown cleanly");
}

void AudioManager::playSound(SoundId sound) {
    if (!mInitialized) {
        LOGW("AudioManager not initialized, cannot play sound: %s", getSoundName(sound));
        return;
    }

    // Sound effect dispatch and logging
    LOGI("[AUDIO] Sound Played: %s (Master Volume: %.2f)", getSoundName(sound), mMasterVolume);
}

void AudioManager::setMasterVolume(float volume) {
    mMasterVolume = clamp(volume, 0.0f, 1.0f);
    if (mOutputMixVolume) {
        // OpenSL volume is in millibels (from SL_MILLIBEL_MIN to 0)
        SLmillibel mb = SL_MILLIBEL_MIN;
        if (mMasterVolume > 0.001f) {
            mb = static_cast<SLmillibel>(2000.0f * std::log10(mMasterVolume));
            if (mb < SL_MILLIBEL_MIN) mb = SL_MILLIBEL_MIN;
            if (mb > 0) mb = 0;
        }
        (*mOutputMixVolume)->SetVolumeLevel(mOutputMixVolume, mb);
    }
}

const char* AudioManager::getSoundName(SoundId sound) const {
    switch (sound) {
        case SoundId::SHOOT: return "SHOOT";
        case SoundId::RELOAD: return "RELOAD";
        case SoundId::ZOMBIE_HIT: return "ZOMBIE_HIT";
        case SoundId::ZOMBIE_DEATH: return "ZOMBIE_DEATH";
        case SoundId::PLAYER_HIT: return "PLAYER_HIT";
        case SoundId::PICKUP: return "PICKUP";
        case SoundId::MENU_CLICK: return "MENU_CLICK";
        default: return "UNKNOWN";
    }
}

} // namespace Engine
