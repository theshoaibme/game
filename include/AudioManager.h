#pragma once

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

#ifdef __APPLE__
#include <OpenAL/al.h>
#include <OpenAL/alc.h>
#else
#include <AL/al.h>
#include <AL/alc.h>
#endif
#include "CustomMath.h"

class AudioManager {
public:
    bool init();
    ALuint loadSound(const std::string& filename);

    ALuint playSound(ALuint buffer, const math::Vec3& position, float volume, bool loop);
    ALuint play3DSound(ALuint buffer, const math::Vec3& worldPosition);

    void updateListenerPosition(const math::Vec3& position, const math::Vec3& forward);
    void stopAll();
    void shutdown();

private:
    struct WavData {
        ALenum format = AL_FORMAT_MONO16;
        ALsizei sampleRate = 44100;
        std::vector<char> samples;
    };

    bool loadWavFile(const std::string& filename, WavData& outData);

    ALCdevice* device_ = nullptr;
    ALCcontext* context_ = nullptr;

    std::unordered_map<std::string, ALuint> loadedBuffers_;
    std::vector<ALuint> activeSources_;
};
