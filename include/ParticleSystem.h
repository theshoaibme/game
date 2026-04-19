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

struct Particle {
    math::Vec3 position{0.0f, 0.0f, 0.0f};
    math::Vec3 velocity{0.0f, 0.0f, 0.0f};
    math::Vec4 color{1.0f, 0.4f, 0.1f, 1.0f};
    float life = 0.0f;
    float size = 0.2f;
    bool active = false;
};

class ParticleSystem {
public:
    ParticleSystem();
    ~ParticleSystem();

    void initBuffers();

    void spawnExplosion(const math::Vec3& position);
    void spawnBlood(const math::Vec3& position, const math::Vec3& direction);
    void spawnHitSpark(const math::Vec3& position, const math::Vec3& color = math::Vec3(1.0f, 0.9f, 0.4f));

    void update(float dt);
    void render(const math::Mat4& vp);

    math::Vec3 getFlashPosition() const { return flashPosition_; }
    float getFlashIntensity() const { return flashIntensity_; }

private:
    static constexpr int kMaxParticles = 512;
    std::vector<Particle> particles_;
    int lastSpawnIndex_ = 0;

    GLuint vao_ = 0;
    GLuint vbo_ = 0;

    math::Vec3 flashPosition_{0.0f, 0.0f, 0.0f};
    float flashTimer_ = 0.0f;
    float flashIntensity_ = 0.0f;
};
