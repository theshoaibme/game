#pragma once

#include <GL/glut.h>
#include <string>
#include <vector>
#include "CustomMath.h"

class SpriteBatcher {
public:
    SpriteBatcher() = default;

    bool init();
    void begin(const math::Mat4& projectionView);
    void end();

    void draw(GLuint texture, 
              const math::Vec3& position, 
              const math::Vec2& size, 
              float rotation, 
              const float color[4], 
              const float uvRect[4]);

private:
    math::Mat4 pvMatrix_;
};
