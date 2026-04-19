/**
 * @file ParticleSystem.cpp
 * @brief Implementation of the GPU-accelerated particle system.
 */

#include "ParticleSystem.h"

#include <random>
#include <algorithm>

/** @brief Constructor. Allocates particle pool. */
ParticleSystem::ParticleSystem() : particles_(kMaxParticles) {
}

/** @brief Destructor. Cleans up OpenGL buffers. */
ParticleSystem::~ParticleSystem() {
    if (vbo_ != 0) glDeleteBuffers(1, &vbo_);
    if (vao_ != 0) glDeleteVertexArrays(1, &vao_);
}

/**
 * @brief Spawns a fiery explosion effect at a world position.
 * 
 * @param position The center of the explosion.
 */
void ParticleSystem::spawnExplosion(const math::Vec3& position) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> velDist(-1.0f, 1.0f);
    std::uniform_real_distribution<float> sizeDist(0.1f, 0.5f);
    std::uniform_real_distribution<float> colorT(0.0f, 1.0f);

    flashPosition_ = position;
    flashTimer_ = 0.3f;
    flashIntensity_ = 10.0f;

    int spawned = 0;
    int count = 40;
    for (int i = 0; i < kMaxParticles && spawned < count; ++i) {
        int idx = (lastSpawnIndex_ + i) % kMaxParticles;
        Particle& p = particles_[idx];
        if (p.active) continue;

        p.active = true;
        p.position = position;

        math::Vec3 dir(velDist(rng), velDist(rng) + 1.0f, velDist(rng));
        dir = math::Vec3::normalize(dir);
        p.velocity = dir * (6.0f + 12.0f * colorT(rng));

        const math::Vec4 orange(1.0f, 0.5f, 0.1f, 1.0f);
        const math::Vec4 red(1.0f, 0.15f, 0.05f, 1.0f);
        p.color = math::Vec4::lerp(orange, red, colorT(rng));

        p.life = 1.0f;
        p.size = sizeDist(rng);
        
        spawned++;
        lastSpawnIndex_ = (idx + 1) % kMaxParticles;
    }
}

/**
 * @brief Spawns blood-like red particles.
 * 
 * @param position Origin of the effect.
 * @param direction Primary splatter direction.
 */
void ParticleSystem::spawnBlood(const math::Vec3& position, const math::Vec3& direction) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> velDist(-1.5f, 1.5f);
    std::uniform_real_distribution<float> sizeDist(0.05f, 0.25f);
    std::uniform_real_distribution<float> spread(0.5f, 1.5f);

    int spawned = 0;
    int count = 25;
    for (int i = 0; i < kMaxParticles && spawned < count; ++i) {
        int idx = (lastSpawnIndex_ + i) % kMaxParticles;
        Particle& p = particles_[idx];
        if (p.active) continue;

        p.active = true;
        p.position = position;
        
        math::Vec3 dir = direction + math::Vec3(velDist(rng) * 0.4f, spread(rng), velDist(rng) * 0.4f);
        p.velocity = dir * (4.0f + 3.0f * spread(rng));

        p.color = math::Vec4(0.6f + velDist(rng)*0.1f, 0.0f, 0.0f, 1.0f);
        p.life = 0.8f + (velDist(rng) * 0.2f);
        p.size = sizeDist(rng);
        
        spawned++;
        lastSpawnIndex_ = (idx + 1) % kMaxParticles;
    }
}

/**
 * @brief Spawns a localized flash/spark effect.
 * 
 * @param position Position of the spark.
 * @param color Desired tint for the spark.
 */
void ParticleSystem::spawnHitSpark(const math::Vec3& position, const math::Vec3& color) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> velDist(-1.0f, 1.0f);
    std::uniform_real_distribution<float> sizeDist(0.1f, 0.4f);

    int spawned = 0;
    int count = 15;
    for (int i = 0; i < kMaxParticles && spawned < count; ++i) {
        int idx = (lastSpawnIndex_ + i) % kMaxParticles;
        Particle& p = particles_[idx];
        if (p.active) continue;

        p.active = true;
        p.position = position;

        math::Vec3 dir(velDist(rng), velDist(rng), velDist(rng));
        p.velocity = math::Vec3::normalize(dir) * (8.0f + 10.0f * std::abs(velDist(rng)));

        p.color = math::Vec4(color.x, color.y, color.z, 1.0f);
        p.life = 0.3f;
        p.size = sizeDist(rng);
        
        spawned++;
        lastSpawnIndex_ = (idx + 1) % kMaxParticles;
    }
}

/**
 * @brief Updates particle physics, aging, and lifecycle.
 * 
 * @param dt Delta time since last update.
 */
void ParticleSystem::update(float dt) {
    const math::Vec4 gray(0.35f, 0.35f, 0.35f, 0.0f);

    for (Particle& p : particles_) {
        if (!p.active) continue;

        p.life -= dt * 1.6f;
        if (p.life <= 0.0f) {
            p.active = false;
            continue;
        }

        p.velocity.y += -9.8f * dt;
        p.position.x += p.velocity.x * dt;
        p.position.y += p.velocity.y * dt;
        p.position.z += p.velocity.z * dt;
        
        p.size = std::max(0.02f, p.size - dt * 0.35f);

        const float t = 1.0f - p.life;
        p.color = math::Vec4::lerp(p.color, gray, t * 0.65f);
        p.color.w = p.life;
    }

    if (flashTimer_ > 0.0f) {
        flashTimer_ -= dt;
        flashIntensity_ = std::max(0.0f, 10.0f * (flashTimer_ / 0.3f));
    } else {
        flashIntensity_ = 0.0f;
    }
}

/**
 * @brief Batches and renders all active particles as GL_POINTS.
 * 
 * @param vp The combined View-Projection matrix.
 */
void ParticleSystem::render(const math::Mat4& vp) {
    struct GpuParticle {
        math::Vec3 pos;
        math::Vec4 col;
        float size;
    };

    std::vector<GpuParticle> gpu;
    gpu.reserve(particles_.size());

    for (const Particle& p : particles_) {
        if (!p.active) continue;
        gpu.push_back({p.position, p.color, p.size});
    }

    if (gpu.empty()) return;

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(gpu.size() * sizeof(GpuParticle)), gpu.data(), GL_DYNAMIC_DRAW);

    glPointSize(8.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(gpu.size()));

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
    glBindVertexArray(0);
}

/** @brief Initializes VAO/VBO for particle rendering. */
void ParticleSystem::initBuffers() {
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, kMaxParticles * static_cast<GLsizei>(sizeof(float) * 8), nullptr, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8, reinterpret_cast<void*>(0));

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(float) * 8, reinterpret_cast<void*>(sizeof(float) * 3));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, sizeof(float) * 8, reinterpret_cast<void*>(sizeof(float) * 7));

    glBindVertexArray(0);
}
