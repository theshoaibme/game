/**
 * @file ParticleSystem.h
 * @brief Defines the ParticleSystem class for managing visual special effects.
 */

#pragma once
#define GL_GLEXT_PROTOTYPES 1
#include <vector>

#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#else
#include <GL/gl.h>
#include <GL/glext.h>
#endif

#include "CustomMath.h"

/**
 * @struct Particle
 * @brief Individual particle unit with physics and visual state.
 */
struct Particle {
    math::Vec3 position{0.0f, 0.0f, 0.0f}; /**< Current world position. */
    math::Vec3 velocity{0.0f, 0.0f, 0.0f}; /**< Velocity vector. */
    math::Vec4 color{1.0f, 0.4f, 0.1f, 1.0f}; /**< RGBA color. */
    float life = 0.0f; /**< Remaining lifetime in seconds. */
    float size = 0.2f; /**< Visual scale. */
    bool active = false; /**< true if the particle is alive and should be rendered. */
};

/**
 * @class ParticleSystem
 * @brief Manages pools of particles for effects like explosions, blood, and sparks.
 */
class ParticleSystem {
public:
    /** @brief Constructor. */
    ParticleSystem();
    /** @brief Destructor. */
    ~ParticleSystem();

    /** @brief Initializes OpenGL buffers for point sprite rendering. */
    void initBuffers();

    /** @brief Spawns a radial explosion effect at the given position. */
    void spawnExplosion(const math::Vec3& position);
    /** @brief Spawns a directional blood spray effect. */
    void spawnBlood(const math::Vec3& position, const math::Vec3& direction);
    /** @brief Spawns a brief hit spark effect. */
    void spawnHitSpark(const math::Vec3& position, const math::Vec3& color = math::Vec3(1.0f, 0.9f, 0.4f));

    /** @brief Updates physics for all active particles. */
    void update(float dt);
    /** @brief Renders active particles using point sprites. */
    void render(const math::Mat4& vp);

    /** @return World position of the most recent flash event. */
    math::Vec3 getFlashPosition() const { return flashPosition_; }
    /** @return Intensity of the current fullscreen flash effect. */
    float getFlashIntensity() const { return flashIntensity_; }

private:
    static constexpr int kMaxParticles = 512; /**< Maximum particle pool size. */
    std::vector<Particle> particles_;         /**< Pool of pre-allocated particles. */
    int lastSpawnIndex_ = 0;                  /**< Index for the next particle to spawn. */

    GLuint vao_ = 0; /**< Vertex Array Object for particles. */
    GLuint vbo_ = 0; /**< Vertex Buffer Object for particles. */

    math::Vec3 flashPosition_{0.0f, 0.0f, 0.0f}; /**< Position of explosion flash. */
    float flashTimer_ = 0.0f;                   /**< Timer for flash decay. */
    float flashIntensity_ = 0.0f;                /**< Current flash brightness. */
};
