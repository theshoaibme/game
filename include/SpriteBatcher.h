#pragma once
#define GL_GLEXT_PROTOTYPES 1
#ifdef __APPLE__
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glext.h>
#else
#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glext.h>
#endif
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
              const float uvRect[4],
              bool flipX = false);

    void setMode(int mode);
    void setTime(float t) { uTime_ = t; }

    void setViewProjection(const math::Mat4& vp) { viewProjMatrix_ = vp; }
    math::Mat4 getViewProjection() const { return viewProjMatrix_; }

private:
    math::Mat4 viewProjMatrix_;
    int uMode_ = 0;
    float uTime_ = 0.0f;
    
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
};
