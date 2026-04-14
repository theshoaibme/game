#include "ParticleSystem.h"

#include <random>

#include <glm/gtc/type_ptr.hpp>

ParticleSystem::ParticleSystem() : particles_(kMaxParticles) {
    initBuffers();
}

ParticleSystem::~ParticleSystem() {
    if (vbo_ != 0) {
        glDeleteBuffers(1, &vbo_);
    }
    if (vao_ != 0) {
        glDeleteVertexArrays(1, &vao_);
    }
}

void ParticleSystem::spawnExplosion(const glm::vec3& position) {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> velDist(-1.0f, 1.0f);
    std::uniform_real_distribution<float> sizeDist(0.1f, 0.5f);
    std::uniform_real_distribution<float> colorT(0.0f, 1.0f);

    flashPosition_ = position;
    flashTimer_ = 0.3f;
    flashIntensity_ = 10.0f;

    for (Particle& p : particles_) {
        p.active = true;
        p.position = position;

        glm::vec3 dir(velDist(rng), velDist(rng) + 1.0f, velDist(rng));
        if (glm::length(dir) < 0.001f) {
            dir = glm::vec3(0.0f, 1.0f, 0.0f);
        }
        dir = glm::normalize(dir);
        p.velocity = dir * (6.0f + 12.0f * colorT(rng));

        const glm::vec4 orange(1.0f, 0.5f, 0.1f, 1.0f);
        const glm::vec4 red(1.0f, 0.15f, 0.05f, 1.0f);
        p.color = glm::mix(orange, red, colorT(rng));

        p.life = 1.0f;
        p.size = sizeDist(rng);
    }
}

void ParticleSystem::update(float dt) {
    const glm::vec4 gray(0.35f, 0.35f, 0.35f, 0.0f);

    for (Particle& p : particles_) {
        if (!p.active) {
            continue;
        }

        p.life -= dt * 1.6f;
        if (p.life <= 0.0f) {
            p.active = false;
            continue;
        }

        p.velocity.y += -9.8f * dt;
        p.position += p.velocity * dt;
        p.size = glm::max(0.02f, p.size - dt * 0.35f);

        const float t = 1.0f - p.life;
        p.color = glm::mix(p.color, gray, t * 0.65f);
        p.color.a = p.life;
    }

    if (flashTimer_ > 0.0f) {
        flashTimer_ -= dt;
        flashIntensity_ = glm::max(0.0f, 10.0f * (flashTimer_ / 0.3f));
    } else {
        flashIntensity_ = 0.0f;
    }
}

void ParticleSystem::render(const glm::mat4& vp) {
    struct GpuParticle {
        glm::vec3 pos;
        glm::vec4 col;
        float size;
    };

    std::vector<GpuParticle> gpu;
    gpu.reserve(particles_.size());

    for (const Particle& p : particles_) {
        if (!p.active) {
            continue;
        }
        gpu.push_back({p.position, p.color, p.size});
    }

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(gpu.size() * sizeof(GpuParticle)), gpu.data(), GL_DYNAMIC_DRAW);

    glPointSize(8.0f);
    glEnable(GL_PROGRAM_POINT_SIZE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);

    (void)vp;
    glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(gpu.size()));

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
    glBindVertexArray(0);
}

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
