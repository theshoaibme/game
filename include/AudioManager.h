/**
 * @file AudioManager.h
 * @brief Defines the AudioManager class for handling OpenAL sound playback.
 */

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

/**
 * @class AudioManager
 * @brief Manages audio device initialization, sound loading, and playback.
 */
class AudioManager {
public:
    /**
     * @brief Initializes the OpenAL device and context.
     * @return true if initialization was successful, false otherwise.
     */
    bool init();

    /**
     * @brief Loads a WAV sound file into an OpenAL buffer.
     * @param filename Path to the WAV file.
     * @return The OpenAL buffer ID, or 0 if loading failed.
     */
    ALuint loadSound(const std::string& filename);

    /**
     * @brief Plays a sound at a specific position.
     * @param buffer The OpenAL buffer ID to play.
     * @param position World position to play the sound at.
     * @param volume Playback volume (0.0 to 1.0).
     * @param loop Whether the sound should loop.
     * @return The OpenAL source ID used for playback.
     */
    ALuint playSound(ALuint buffer, const math::Vec3& position, float volume, bool loop);

    /**
     * @brief Plays a sound with 3D spatialization.
     * @param buffer The OpenAL buffer ID to play.
     * @param worldPosition World position for spatialized playback.
     * @return The OpenAL source ID used for playback.
     */
    ALuint play3DSound(ALuint buffer, const math::Vec3& worldPosition);

    /**
     * @brief Updates the listener's position and orientation for 3D audio.
     * @param position Listener position in world space.
     * @param forward Listener forward direction vector.
     */
    void updateListenerPosition(const math::Vec3& position, const math::Vec3& forward);

    /**
     * @brief Stops all currently active sound sources.
     */
    void stopAll();

    /**
     * @brief Shuts down the OpenAL device and cleans up resources.
     */
    void shutdown();

private:
    /**
     * @struct WavData
     * @brief Temporary structure to hold loaded WAV file data.
     */
    struct WavData {
        ALenum format = AL_FORMAT_MONO16; /**< Audio format (e.g., mono/stereo 16-bit). */
        ALsizei sampleRate = 44100;       /**< Samples per second. */
        std::vector<char> samples;        /**< Raw audio sample data. */
    };

    /**
     * @brief Internal helper to load and parse a WAV file.
     * @param filename Path to the WAV file.
     * @param outData Reference to store the loaded data.
     * @return true if successful, false otherwise.
     */
    bool loadWavFile(const std::string& filename, WavData& outData);

    ALCdevice* device_ = nullptr;   /**< OpenAL device pointer. */
    ALCcontext* context_ = nullptr; /**< OpenAL context pointer. */

    std::unordered_map<std::string, ALuint> loadedBuffers_; /**< Map of filenames to loaded OpenAL buffers. */
    std::vector<ALuint> activeSources_;                   /**< List of currently active OpenAL source IDs. */
};
