#pragma once

#include <vector>

#include <GL/glew.h>
#include <glm/glm.hpp>

struct Particle {
    glm::vec3 position{0.0f};
    glm::vec3 velocity{0.0f};
    glm::vec4 color{1.0f, 0.4f, 0.1f, 1.0f};
    float life = 0.0f;
    float size = 0.2f;
    bool active = false;
};

class ParticleSystem {
public:
    ParticleSystem();
    ~ParticleSystem();

    void spawnExplosion(const glm::vec3& position);
    void update(float dt);
    void render(const glm::mat4& vp);

    glm::vec3 getFlashPosition() const { return flashPosition_; }
    float getFlashIntensity() const { return flashIntensity_; }

private:
    void initBuffers();

    static constexpr int kMaxParticles = 200;
    std::vector<Particle> particles_;

    GLuint vao_ = 0;
    GLuint vbo_ = 0;

    glm::vec3 flashPosition_{0.0f};
    float flashTimer_ = 0.0f;
    float flashIntensity_ = 0.0f;
};
