#pragma once

#include <GL/glut.h>
#include "CustomMath.h"
#include "SpriteBatcher.h"

class BackgroundRenderer {
public:
    BackgroundRenderer();
    ~BackgroundRenderer();

    bool init(const char* backgroundTexture);
    void draw(SpriteBatcher& batcher, const math::Vec2& cameraPos);
    void setParallaxScale(float scale);
    void cleanup();

private:
    GLuint bgTexture_ = 0;
    float parallaxScale_ = 0.5f;  // Parallax effect scale
    bool initialized_ = false;
};
