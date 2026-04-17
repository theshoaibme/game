#pragma once

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif
#include <vector>
#include "SpriteBatcher.h"
#include "CustomMath.h"

class ParallaxSystem {
public:
    void init(GLuint farTexture, GLuint nearTexture);
    void initBackground(GLuint bgTexture);  // NEW: separate background texture
    void draw(SpriteBatcher& batcher, const math::Vec3& camPos);

private:
    GLuint farTex_ = 0;
    GLuint nearTex_ = 0;
    GLuint bgTex_ = 0;   // NEW: the purpose-built full background scene
};
