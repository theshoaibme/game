#define GL_SILENCE_DEPRECATION
#include "AudioManager.h"

#include <algorithm>
#include <fstream>
#include <iostream>

namespace {
template <typename T>
T readLE(std::ifstream& file) {
    T value{};
    file.read(reinterpret_cast<char*>(&value), sizeof(T));
    return value;
}
}

bool AudioManager::init() {
    device_ = alcOpenDevice(nullptr);
    if (!device_) {
        return false;
    }

    context_ = alcCreateContext(device_, nullptr);
    if (!context_ || !alcMakeContextCurrent(context_)) {
        return false;
    }

    alDistanceModel(AL_INVERSE_DISTANCE_CLAMPED);
    return true;
}

ALuint AudioManager::loadSound(const std::string& filename) {
    auto it = loadedBuffers_.find(filename);
    if (it != loadedBuffers_.end()) {
        return it->second;
    }

    WavData wav;
    if (!loadWavFile(filename, wav)) {
        std::cerr << "Failed to load wav: " << filename << std::endl;
        return 0;
    }

    ALuint buffer = 0;
    alGenBuffers(1, &buffer);
    alBufferData(buffer, wav.format, wav.samples.data(), static_cast<ALsizei>(wav.samples.size()), wav.sampleRate);

    loadedBuffers_[filename] = buffer;
    return buffer;
}

ALuint AudioManager::playSound(ALuint buffer, const math::Vec3& position, float volume, bool loop) {
    if (buffer == 0) {
        return 0;
    }

    ALuint source = 0;
    alGenSources(1, &source);
    alSourcei(source, AL_BUFFER, static_cast<ALint>(buffer));
    alSource3f(source, AL_POSITION, position.x, position.y, position.z);
    alSourcef(source, AL_GAIN, volume);
    alSourcei(source, AL_LOOPING, loop ? AL_TRUE : AL_FALSE);
    alSourcePlay(source);

    activeSources_.push_back(source);
    return source;
}

ALuint AudioManager::play3DSound(ALuint buffer, const math::Vec3& worldPosition) {
    return playSound(buffer, worldPosition, 1.0f, false);
}

void AudioManager::updateListenerPosition(const math::Vec3& position, const math::Vec3& forward) {
    alListener3f(AL_POSITION, position.x, position.y, position.z);

    const float orient[6] = {
        forward.x, forward.y, forward.z,
        0.0f, 1.0f, 0.0f,
    };
    alListenerfv(AL_ORIENTATION, orient);
}

void AudioManager::stopAll() {
    for (ALuint source : activeSources_) {
        alSourceStop(source);
        alDeleteSources(1, &source);
    }
    activeSources_.clear();
}

void AudioManager::shutdown() {
    stopAll();

    for (const auto& [_, buffer] : loadedBuffers_) {
        alDeleteBuffers(1, &buffer);
    }
    loadedBuffers_.clear();

    if (context_) {
        alcMakeContextCurrent(nullptr);
        alcDestroyContext(context_);
        context_ = nullptr;
    }

    if (device_) {
        alcCloseDevice(device_);
        device_ = nullptr;
    }
}

bool AudioManager::loadWavFile(const std::string& filename, WavData& outData) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    char riff[4] = {};
    file.read(riff, 4);
    if (std::string(riff, 4) != "RIFF") {
        return false;
    }

    (void)readLE<uint32_t>(file);

    char wave[4] = {};
    file.read(wave, 4);
    if (std::string(wave, 4) != "WAVE") {
        return false;
    }

    uint16_t channels = 0;
    uint32_t sampleRate = 0;
    uint16_t bitsPerSample = 0;
    bool foundFmt = false;
    bool foundData = false;

    while (file && (!foundFmt || !foundData)) {
        char chunkId[4] = {};
        file.read(chunkId, 4);
        if (!file) {
            break;
        }

        const uint32_t chunkSize = readLE<uint32_t>(file);
        const std::string id(chunkId, 4);

        if (id == "fmt ") {
            const uint16_t audioFormat = readLE<uint16_t>(file);
            channels = readLE<uint16_t>(file);
            sampleRate = readLE<uint32_t>(file);
            (void)readLE<uint32_t>(file);
            (void)readLE<uint16_t>(file);
            bitsPerSample = readLE<uint16_t>(file);

            if (chunkSize > 16) {
                file.seekg(chunkSize - 16, std::ios::cur);
            }

            if (audioFormat != 1) {
                return false;
            }
            foundFmt = true;
        } else if (id == "data") {
            outData.samples.resize(chunkSize);
            file.read(outData.samples.data(), chunkSize);
            foundData = true;
        } else {
            file.seekg(chunkSize, std::ios::cur);
        }
    }

    if (!foundFmt || !foundData) {
        return false;
    }

    if (channels == 1 && bitsPerSample == 8) {
        outData.format = AL_FORMAT_MONO8;
    } else if (channels == 1 && bitsPerSample == 16) {
        outData.format = AL_FORMAT_MONO16;
    } else if (channels == 2 && bitsPerSample == 8) {
        outData.format = AL_FORMAT_STEREO8;
    } else if (channels == 2 && bitsPerSample == 16) {
        outData.format = AL_FORMAT_STEREO16;
    } else {
        return false;
    }

    outData.sampleRate = static_cast<ALsizei>(sampleRate);
    return true;
}
