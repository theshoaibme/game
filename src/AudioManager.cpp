/**
 * @file AudioManager.cpp
 * @brief Implementation of the AudioManager using OpenAL.
 */

#include "AudioManager.h"

#include <algorithm>
#include <fstream>
#include <iostream>

namespace {
/**
 * @brief Helper template to read little-endian values from a stream.
 */
template <typename T>
T readLE(std::ifstream& file) {
    T value{};
    file.read(reinterpret_cast<char*>(&value), sizeof(T));
    return value;
}
}

/**
 * @brief Initializes OpenAL device and context.
 * @return true if initialization succeeded.
 */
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

/**
 * @brief Loads a WAV file into an OpenAL buffer and caches it.
 * @param filename Path to the audio file.
 * @return The OpenAL buffer ID.
 */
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

/**
 * @brief Plays a sound buffer at a specific position.
 * @return The OpenAL source ID created for playback.
 */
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

/**
 * @brief Plays a sound in 3D space with default settings.
 */
ALuint AudioManager::play3DSound(ALuint buffer, const math::Vec3& worldPosition) {
    return playSound(buffer, worldPosition, 1.0f, false);
}

/**
 * @brief Updates the listener's spatial properties in the OpenAL engine.
 */
void AudioManager::updateListenerPosition(const math::Vec3& position, const math::Vec3& forward) {
    alListener3f(AL_POSITION, position.x, position.y, position.z);

    const float orient[6] = {
        forward.x, forward.y, forward.z,
        0.0f, 1.0f, 0.0f,
    };
    alListenerfv(AL_ORIENTATION, orient);
}

/**
 * @brief Stops all active sound sources and clears the active source list.
 */
void AudioManager::stopAll() {
    for (ALuint source : activeSources_) {
        alSourceStop(source);
        alDeleteSources(1, &source);
    }
    activeSources_.clear();
}

/**
 * @brief Shuts down the audio system and cleans up all resources.
 */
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

/**
 * @brief Internal helper to parse a WAV file into raw PCM samples.
 */
bool AudioManager::loadWavFile(const std::string& filename, WavData& outData) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    char riff[4] = {};
    file.read(riff, 4);
    if (std::string(riff, 4) != "RIFF") {
        std::cerr << "WAV Error: Not a RIFF file (" << std::string(riff, 4) << ")" << std::endl;
        return false;
    }

    (void)readLE<uint32_t>(file);

    char wave[4] = {};
    file.read(wave, 4);
    if (std::string(wave, 4) != "WAVE") {
        std::cerr << "WAV Error: Not a WAVE file (" << std::string(wave, 4) << ")" << std::endl;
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
        const auto chunkDataStart = file.tellg();

        if (id == "fmt ") {
            uint16_t audioFormat = readLE<uint16_t>(file);
            channels = readLE<uint16_t>(file);
            sampleRate = readLE<uint32_t>(file);
            (void)readLE<uint32_t>(file);
            (void)readLE<uint16_t>(file);
            bitsPerSample = readLE<uint16_t>(file);

            if (audioFormat == 65534) { // WAVE_FORMAT_EXTENSIBLE
                if (chunkSize >= 40) {
                    uint16_t cbSize = readLE<uint16_t>(file);
                    if (cbSize >= 22) {
                        (void)readLE<uint16_t>(file); // wValidBitsPerSample
                        (void)readLE<uint32_t>(file); // dwChannelMask
                        audioFormat = readLE<uint16_t>(file); // Actual sub-format
                    }
                }
            }

            if (audioFormat != 1) {
                std::cerr << "WAV Error: Not a PCM file (format: " << audioFormat << ")" << std::endl;
                return false;
            }
            foundFmt = true;
        } else if (id == "data") {
            if (bitsPerSample == 24) {
                // Convert 24-bit to 16-bit
                const size_t numSamples = chunkSize / 3;
                outData.samples.resize(numSamples * 2);
                for (size_t i = 0; i < numSamples; ++i) {
                    char b[3];
                    file.read(b, 3);
                    // b[0] is LSB, b[1] is Mid, b[2] is MSB
                    // We take Mid and MSB for 16-bit
                    outData.samples[i * 2 + 0] = b[1];
                    outData.samples[i * 2 + 1] = b[2];
                }
                bitsPerSample = 16; // Now it's 16-bit
            } else {
                outData.samples.resize(chunkSize);
                file.read(outData.samples.data(), chunkSize);
            }
            foundData = true;
        }

        // Always skip to the end of the chunk
        file.seekg(chunkDataStart + static_cast<std::streamoff>(chunkSize), std::ios::beg);
    }

    if (!foundFmt || !foundData) {
        std::cerr << "WAV Error: Missing fmt (" << foundFmt << ") or data (" << foundData << ") chunk" << std::endl;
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
        std::cerr << "WAV Error: Unsupported format. Channels: " << channels << ", Bits: " << bitsPerSample << std::endl;
        return false;
    }

    outData.sampleRate = static_cast<ALsizei>(sampleRate);
    return true;
}
