#pragma once

#ifdef __APPLE__
#include <OpenGL/gl.h>
#else
#include <GL/gl.h>
#endif
#include <vector>
#include "CustomMath.h"
#include "SpriteBatcher.h"

class BackgroundRenderer {
public:
    BackgroundRenderer();
    ~BackgroundRenderer();

    bool init(const std::vector<const char*>& texturePaths);
    void draw(SpriteBatcher& batcher, const math::Vec2& cameraPos);
    void setParallaxScale(float scale);
    void cleanup();

private:
    std::vector<GLuint> bgTextures_;
    float parallaxScale_ = 0.5f;  // Parallax effect scale for the layers
    bool initialized_ = false;
};
